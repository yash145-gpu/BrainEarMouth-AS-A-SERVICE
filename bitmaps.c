#include<stdio.h>
#include<stdlib.h>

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
////////
