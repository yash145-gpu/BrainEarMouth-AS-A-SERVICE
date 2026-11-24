#include <time.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define BRD 0x80
#define UNI 0x81
#define CHUNK 0x82
#define ACK 0x83
#define HDR 0x84
#define UMSG 0x85
#define SENT1 0x86
#define NEWF 0x88
#define FYLE 0x99
#define RECV1 0x91
#define HdrAck 0xFFFF
#define BitMAck 0xFFFE

static uint64_t now;
static inline void tick(void);

typedef struct {
    uint16_t port;
    uint16_t tx;
    uint16_t rx;
    size_t ID;
}System;

System * self;

typedef struct{
    uint8_t type;//Helo//Hi//HBT//ACK//HDR//CHNK//MSG//
    size_t id;
    uint16_t src;
    uint16_t des;
    uint16_t seq;
    uint16_t size;
}Msg;
///////////
typedef struct{
size_t qlen;
size_t size;
FILE * fp;
size_t h;
size_t t;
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
//////////
///BITMAP
//BITMAP HLPRS

static const unsigned char offbit[8] = {1, 2, 4, 8, 16, 32, 64, 128};


typedef struct{
unsigned char* bitmap;
size_t len;
}BitMap;

BitMap* makeBitMap(size_t len){
BitMap* bm = (BitMap*)malloc(sizeof(BitMap));
len = (len+7)/8;
if(!len)len=1;
bm->len=len;
bm->bitmap = (unsigned char*)calloc(len,1); 
return bm;
}

unsigned char getbit(unsigned char * bitmap, int bit){
    return bitmap[bit / 8] & offbit[bit % 8];
}

unsigned char setbit(unsigned char * bitmap, int bit){
    bitmap[bit / 8] |= offbit[bit % 8];
}

unsigned char flipbit(unsigned char * bitmap, int bit){
    bitmap[bit / 8] ^= offbit[bit % 8];
}

void clrbit(unsigned char *bitmap, size_t bit) {
    bitmap[bit / 8] &= ~offbit[bit % 8];
}

int allset(unsigned char* bitmap,size_t len){
	int bytes  = len/8;
	for (size_t i = 0; i < bytes; i++)
        if (bitmap[i] != 0xFF) return 0;
	int rem = len%8;
	if(rem){
	for(size_t i=0;i<rem;i++){
		if(!(bitmap[bytes]&(1u<<i)))return 0;
	}
	}
	return 1;

}

///
////////

//LIST

typedef struct Txlist{
uint16_t des;
size_t id;
FILE* fp;
size_t chunkcnt;
size_t chunksize;
BitMap* bitmap;
uint8_t status;
uint64_t TS;
struct Txlist * next;
}Txlist;

typedef struct Rxlist{
uint16_t src;
size_t id;
FILE* fp;
size_t chunkcnt;
size_t chunksize;
BitMap* bitmap;
uint8_t status;
uint64_t TS;
struct Rxlist * next;
}Rxlist;

typedef struct{
Rxlist* head;
size_t size;
}RxlistHead;

RxlistHead RxlistChain;

typedef struct{
Txlist* head;
size_t size;
}TxlistHead;

TxlistHead TxlistChain;


Txlist* TxlistEntry(uint16_t des,size_t id,FILE* fp,size_t chunkcnt,size_t chunksize,BitMap* bitmap,uint8_t status){
Txlist * tmp = TxlistChain.head;
Txlist * node = (Txlist*)malloc(sizeof(Txlist));
node->des=des;
node->id=id;
node->fp=fp;
node->chunkcnt=chunkcnt;
node->chunksize=chunksize;
node->bitmap=bitmap;
tick();
node->TS=now;
node->status=status;
node->next=NULL;
if(tmp!=NULL)
{while(tmp->next != NULL)tmp=tmp->next;
tmp->next=node;
}else{
TxlistChain.head=node;
}
TxlistChain.size+=1;
return node;
}

void TxlistEvict(Txlist *node){
  for (Txlist **pp = &TxlistChain.head; *pp; pp = &(*pp)->next)
    if (*pp == node){
      *pp = node->next;           
      if (node->bitmap){ 
	      free(node->bitmap->bitmap); 
	      free(node->bitmap); 
      }
      fclose(node->fp);
      free(node);
      TxlistChain.size-=1;
      return;
    }
}

Txlist* getTxNode(uint16_t des, size_t id){
  for (Txlist *t = TxlistChain.head; t; t = t->next)
    if (t->des == des && t->id == id) return t;
  return NULL;
}


Rxlist* RxlistEntry(uint16_t src,size_t id,FILE* fp,size_t chunkcnt,size_t chunksize,BitMap* bitmap,uint8_t status){
Rxlist * tmp = RxlistChain.head;
Rxlist * node = (Rxlist*)calloc(1,sizeof(Rxlist));
node->src=src;
node->id=id;
node->fp=fp;
node->chunkcnt=chunkcnt;
node->chunksize=chunksize;
node->bitmap=bitmap;
tick();
node->status=status;
node->TS=now;
if(tmp!=NULL){
while(tmp->next != NULL)tmp=tmp->next;
tmp->next=node;
}else{
RxlistChain.head=node;
}
RxlistChain.size+=1;
return node;
}

void RxlistEvict(Rxlist *node){
  for (Rxlist **pp = &RxlistChain.head; *pp; pp = &(*pp)->next)
    if (*pp == node){
      *pp = node->next;
      if (node->bitmap){
	      free(node->bitmap->bitmap);
	      free(node->bitmap);
      }
      if (node->fp) fclose(node->fp);
      free(node);
      RxlistChain.size-=1;
      return;
    }
}

Rxlist* getRxNode(uint16_t src, size_t id){
  for (Rxlist *r = RxlistChain.head; r; r = r->next)
    if (r->src == src && r->id == id) return r;
  return NULL;
}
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

///TIME

static inline void tick(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    now = (uint64_t)ts.tv_sec * 1000ULL + (uint64_t)ts.tv_nsec / 1000000ULL;
}

void check(cirq* cqmw)
{
    tick();
    for (Txlist *t = TxlistChain.head; t; t = t->next) {
        if ((t->status == HDR || t->status == SENT1) && (now - t->TS > 8000)) {
            post(t, cqmw);
            t->TS = now;
        }
    }

    for (Rxlist *r = RxlistChain.head; r; r = r->next) {
        if (r->status == RECV1 && now - r->TS > 3000) {
            sendBitmapAck(r, cqmw);
            r->TS = now;
        }
    }
}

