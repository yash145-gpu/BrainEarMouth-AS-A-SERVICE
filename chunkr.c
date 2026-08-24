#include<stdint.h>
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
int main(int argc, char* argv[]) {
    char *dir = argv[2];
    uint32_t p=0,parts = atoi(argv[3]);
    uint16_t i = 0,meta=0,size,n;
    FILE* fp = fopen(argv[1], "rb");
    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    rewind(fp);
    uint16_t plen = (size+parts-1)/parts;
    char buf[plen],pth[32];
    while(p<parts){
	sprintf(pth,"%s/out%d",dir,p);
	FILE* out = fopen(pth,"wb");
    	sprintf(buf,"%d",p);
	meta = 0x8000;
	fwrite(&meta,1,2,out);
        size = strlen(buf);
	fwrite(&size,1,2,out);
	fwrite(buf,1,size,out);
	n=fread(buf, 1,plen,fp);
	meta=1;
	fwrite(&meta,1,2,out);
	fwrite(&plen,1,2,out);
	fwrite(buf,1,n,out);
	p+=1;
	fclose(out);
	if(n==0)break;
	}
	fclose(fp);
    return 0;
}
