#include "types.h"
#include "cirq.c"
#include "bitmaps.c"
#include "lists.c"
#include "clk.c"
#include "postman.c"

FILE * openpath(char * fname,char *mode,char* dir){
    char path[100];
    sprintf(path,"%s/%s",dir,fname);
    FILE* fp = fopen(path, mode);
    return fp;
}

FILE * opencirq(char * fname,char *mode,char* dir){
    FILE* fp = openpath(fname, mode,dir);
    setvbuf(fp, NULL, _IONBF, 0);
    size_t zero[2]={0};
    fwrite(zero,sizeof(size_t),2,fp);
    return fp;
}

int main(int argc, char *argv[]){
    uint16_t port = (uint16_t)atoi(argv[2]); 
    uint16_t txx =(uint16_t)atoi(argv[3]);
    uint16_t rxx = (uint16_t)atoi(argv[4]);
    System me = {port,txx,rxx};
    self = &me;
    System srvs[32];
    uint16_t nsys = 0;

    unsigned char rbuf[me.rx], tbuf[me.tx], ubuf[me.rx], mbuf[me.tx];
    char *dirs = argv[1];

    FILE* fwm = opencirq("B2M","r+b",dirs);
    FILE* fwu = opencirq("B2U","r+b",dirs);
    FILE* fe = opencirq("E2B","r+b",dirs);
    FILE* fu = opencirq("U2B","r+b",dirs);

    cirq cqmw = {32,txx,fwm,0,0}; 
    cirq cquw = {32,rxx,fwu,0,0}; 
    cirq cqer = {32,rxx,fe,0,0};  
    cirq cqur = {32,txx,fu,0,0};  

    char *eargs[] = {"ear.c", dirs, argv[2], argv[4], NULL};
    char *margs[] = {"mouth.c", dirs, argv[3], NULL};
    char *uargs[] = {"ui.c", dirs, argv[4], argv[3], NULL};
    if (fork()== 0)execv("./ear", eargs);
    if (fork()== 0)execv("./mouth", margs);
    if (fork()== 0)execv("./ui", uargs);

    FILE *fp = fopen(argv[5], "r");
    while (fscanf(fp, "%hu %hu %hu", &srvs[nsys].port, &srvs[nsys].tx, &srvs[nsys].rx)== 3){
        if (srvs[nsys].port == me.port) continue;
        srvs[nsys].tx = (srvs[nsys].tx < me.rx)? srvs[nsys].tx : me.rx;
        srvs[nsys].rx = (srvs[nsys].rx < me.tx)? srvs[nsys].rx : me.tx;
        srvs[nsys].ID = 0;
        nsys++;
    }
    fclose(fp);

    Msg msg;
    uint16_t i, brd;
    int idle;
    
    while(1){
        idle = 1;
        
        if(GET(rbuf,rxx,&cqer)){
            idle = 0;
            memcpy(&msg,rbuf,sizeof(msg));
            
            switch(msg.type){
                case BRD:
                case UNI:
                    PRD(rbuf,rxx,&cquw);
                    break;

                case ACK: {
                    Txlist *node = getTxNode(msg.src, msg.id);
                    if(!node) break;
                    if(node->status==HDR){        
                        TxlistEvict(node);
                        node = getTxNode(msg.src, msg.id);
                        post(node,&cqmw);
                        break;
                    }
                    if(!node->bitmap || msg.seq==HdrAck){
                        TxlistEvict(node); 
                        break;
                    }
                    if(msg.seq!=BitMAck) break;    
                    memcpy(node->bitmap->bitmap,rbuf+sizeof(Msg), node->bitmap->len);
                    if (allset(node->bitmap->bitmap, node->chunkcnt)){
                        TxlistEvict(node);
                        break;
                    }
                    printf("Retransmiting to %u\n", msg.des);
                    post(node,&cqmw);
                    break;
                }

                case HDR: {
                    Rxlist *r = getRxNode(msg.src, msg.id);
                    if (r){        
                        sendAck(msg.src, msg.id,HdrAck, &cqmw);
                        break;
                    }
                    size_t chunkcnt = msg.seq;     
                    size_t chunksize = msg.size;
                    char fname[100];
                    uint16_t namelen=0;
                    memcpy(&namelen,rbuf+sizeof(Msg),2);
                    memcpy(fname,rbuf+sizeof(Msg)+2,namelen);    
                    fname[namelen]='\0';
                    
                    printf(" File hdr: %s Chunks %u Size %u)\n", fname, chunkcnt, chunksize);
                    
                    FILE *fp = openpath(fname,"w+b",dirs);
                    
                    BitMap *bm = makeBitMap(chunkcnt);
                    r = RxlistEntry(msg.src, msg.id, fp, chunkcnt, chunksize, bm, HDR);
                    
                    sendAck(msg.src, msg.id, HdrAck, &cqmw);  
                    break;
                }

                case CHUNK: {
                    Rxlist *r = getRxNode(msg.src, msg.id);
                    if(!r) break;
                    setbit(r->bitmap->bitmap,msg.seq);
                    fseek(r->fp,msg.seq*r->chunksize,SEEK_SET);
                    fwrite(rbuf + sizeof(Msg),1,msg.size,r->fp);
                    fflush(r->fp);
                    
                    if(allset(r->bitmap->bitmap,r->chunkcnt)){
                        printf("File sucessfully received.\n");
                        sendBitmapAck(r,&cqmw);        
                        RxlistEvict(r);
                    }    
                    break;
                }
            }
        }

        if(GET(tbuf,txx,&cqur)){
            idle = 0;
            memcpy(&msg,tbuf,sizeof(msg));
            
            switch(msg.type){
                    
                case BRD:    
                    brd = 1;
                case UNI:    
                    if(msg.type == 0x81) brd = 0;
                    msg.src = me.port;
                    msg.size = (msg.size < txx - sizeof(msg))? msg.size : txx - sizeof(msg);
                    
                    for(i = 0; i < nsys; i++){
                        if(brd || srvs[i].port == msg.des){
                            msg.des = srvs[i].port;
                            memset(mbuf,0,txx);
                            memcpy(mbuf,&msg,sizeof(msg));
                            memcpy(mbuf+sizeof(msg),tbuf+sizeof(msg),msg.size);
                            PRD(mbuf,txx,&cqmw);
                            if(msg.type==0x81) break;
                        }
                    }
                    break;
            
                case FYLE: {
                    char fname[100];
                    memcpy(fname,tbuf+sizeof(Msg),msg.size);
                    fname[msg.size]='\0';
                    
                    FILE* fp = fopen(fname,"rb");
                    if(!fp)break;
                    
                    int si;
                    for(si=0;si<nsys;si++) if(srvs[si].port==msg.des) break;
                    if(si==nsys) break;
                    
                    postman(fp,fname,msg.size,0,NEWF,&srvs[si],&cqmw);
                    break;    
                }
            }
        }
        checklists(&cqmw);
        fflush(stdout); 
        if(idle)usleep(10000);
    }
    return 0;
}
