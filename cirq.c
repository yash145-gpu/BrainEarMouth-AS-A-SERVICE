////////////
///CircularQ
///
typedef struct{
size_t qlen;//slots
size_t size;//size of slot
FILE * fp;
size_t h;//Head
size_t t;//Tail
}cirq;

#define offset 2*sizeof(size_t)
int PRD(void *buf , size_t len, cirq *cq){
if(len > cq->size)return -1;
fseek(cq->fp,0,SEEK_SET);
size_t ht[2];
fread(ht,sizeof(size_t),2,cq->fp);
cq->h=ht[0];
cq->t=ht[1];
if(!(((cq->t+1) % cq->qlen) == cq->h)){
fseek(cq->fp,(cq->t*cq->size)+offset,SEEK_SET);
fwrite(buf,len,1,cq->fp);
fflush(cq->fp);

cq->t=(cq->t+1)%cq->qlen;
fseek(cq->fp,sizeof(size_t),SEEK_SET);
fwrite(&cq->t,sizeof(size_t),1,cq->fp);
fflush(cq->fp);
return 1;
}
return 0;
}

int GET(void *buf,size_t len,cirq *cq){
if(len > cq->size)return -1;
fseek(cq->fp,0,SEEK_SET);
size_t ht[2];
fread(ht,sizeof(size_t),2,cq->fp);
cq->h=ht[0];
cq->t=ht[1];

if(!(cq->h == cq->t)){
fseek(cq->fp,(cq->h*cq->size)+offset,SEEK_SET);
fread(buf,len,1,cq->fp);

cq->h=(cq->h+1)%cq->qlen;
fseek(cq->fp,0,SEEK_SET);
fwrite(&cq->h,sizeof(size_t),1,cq->fp);
fflush(cq->fp);
return 1;
}
 return 0;
}

