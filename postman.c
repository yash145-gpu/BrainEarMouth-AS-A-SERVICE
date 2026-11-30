/////////
//POSTMAN
void post(Txlist * node,cirq* cqmw);

void postman(void * data,char* fname,uint16_t flen,size_t size,uint8_t flags , System *pr,cirq* cqmw){

if(flags==UMSG){
FILE* fp = tmpfile();
fwrite((char*)data+sizeof(Msg),1,size,fp);
data = (void*)fp;
}

fseek((FILE*)data, 0, SEEK_END);
size_t fsize = ftell((FILE*)data);
rewind((FILE*)data);

size_t chunksize = pr->rx - sizeof(Msg);
size_t chunkcnt = (fsize + chunksize - 1) / chunksize;
if(chunkcnt == 0)chunkcnt = 1;

int id = pr->ID;
pr->ID+=1;


Msg hdr;
hdr.type=HDR;
hdr.id = id;
hdr.src=self->port;
hdr.des=pr->port;
hdr.seq=chunkcnt;
hdr.size=chunksize;
BitMap *bitm = makeBitMap(chunkcnt);

char buf[self->tx];
memcpy(buf,&hdr,sizeof(hdr));
memcpy(buf+sizeof(hdr),&flen,sizeof(uint16_t));
memcpy(buf+sizeof(hdr)+sizeof(uint16_t),fname,flen);

FILE* fph = tmpfile();

fwrite(buf,sizeof(hdr)+sizeof(uint16_t)+flen,1, fph);
fflush(fph);
post(TxlistEntry(pr->port,id,(FILE*)fph,1,sizeof(Msg),NULL,HDR), cqmw);

TxlistEntry(pr->port,id,(FILE*)data,chunkcnt,chunksize,bitm,CHUNK);

return;
}

void sendChunk(Txlist* node, size_t seq, cirq* cqmw){
    Msg msg;
    char buf[self->tx];
    memset(buf, 0, self->tx); 

    if (node->status == HDR){
        fseek(node->fp, 0, SEEK_SET);
        fread(buf, 1, self->tx, node->fp);
        PRD(buf, self->tx, cqmw); 
        return;
    }

    msg.type = (node->status == HDR) ? CHUNK : node->status;
    
    msg.id = node->id;
    msg.src = self->port;
    msg.des = node->des;
    msg.seq = seq;
    
    fseek(node->fp, seq * node->chunksize, SEEK_SET);
    size_t n=fread(buf + sizeof(Msg), 1, node->chunksize, node->fp);
    msg.size = n;
    memcpy(buf, &msg, sizeof(Msg));
    
    PRD(buf, self->tx, cqmw); 
}

void post(Txlist* node,cirq* cqmw){
if(node->chunkcnt == 1){
	sendChunk(node,0,cqmw);
}
else{
for(size_t i=0;i<node->chunkcnt;i++){
	if(!getbit(node->bitmap->bitmap,i)){
	sendChunk(node,i,cqmw);
	usleep(1000);
	}
   }
if(node->status!=HDR)node->status = SENT1;
}
return;
}

static void sendBitmapAck(Rxlist *r, cirq *cqmw)
{
    size_t bitmap_bytes = (r->chunkcnt + 7) / 8;
    if (sizeof(Msg) + bitmap_bytes > self->tx) return;
Msg ack;
    ack.type    = ACK;
    ack.id      = r->id;
    ack.src     = self->port;
    ack.des     = r->src;
    ack.seq     = 0xFFFE;   
    ack.size    = (uint16_t)bitmap_bytes;
    char buf[self->tx];
    memcpy(buf,&ack,sizeof(ack));
    memcpy(buf + sizeof(ack), r->bitmap->bitmap, bitmap_bytes);
    PRD(buf, sizeof ack + bitmap_bytes, cqmw);
}

void sendAck(uint16_t des, size_t id, uint16_t seq, cirq *cqmw)
{
    Msg ack;
    memset(&ack, 0, sizeof ack);

    ack.type = ACK;
    ack.id   = id;
    ack.src  = self->port;
    ack.des  = des;
    ack.seq  = seq;
    ack.size = 0;

    PRD(&ack, sizeof ack, cqmw);
}
