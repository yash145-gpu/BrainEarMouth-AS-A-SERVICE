//what: Create Chunks with a way to reconstruct without sorting 
//How : For every chunk - 3 feilds : type , seq , size
//types: 1->System , 0->User
//From this we can divide chunks in config size(if parts.size > config.size)
//First 2bytes->type(1b)+seq(15b) = 32767 max sequence
//Second 2bytes->size(16b) = 65535 max chunk size
//With this 4byte header we can send maximum of 2.1Gb of data (if config and nature allows)
#include<stdint.h>
#include<stdio.h>
//#include<stdlib.h>
int main(int argc, char* argv[]) {
    uint16_t parts = atoi(argv[3]);
    uint16_t p=0,meta=0,size,n;
    FILE* fp = fopen(argv[1], "rb");
    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    rewind(fp);
    uint16_t plen = (size+parts-1)/parts;
    char buf[plen],pth[32];
    FILE* out = fopen(argv[2],"wb");
    
    meta = 0x8000 | parts;
    fwrite(&meta,1,2,out);
    fwrite(&plen,1,2,out);
    meta = 0;
    while(p<parts){
	if((n=fread(buf, 1,plen,fp))==0)break;
	meta = p;
	//	meta = meta&0x7fff;
	fwrite(&meta,1,2,out);
	fwrite(&n,1,2,out);
	printf("\n%d\n",n);
	fwrite(buf,1,n,out);
	p+=1;
	}

	fclose(out);
	fclose(fp);
    return 0;
}
