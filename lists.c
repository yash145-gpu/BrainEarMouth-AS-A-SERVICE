////////
//LISTS
//
static inline void tick(void);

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
////////////////////////////////////////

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
