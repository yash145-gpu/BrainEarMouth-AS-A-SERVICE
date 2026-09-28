//What : Reconstruct file from chunks without sorting the order
//How : get chunklen from system msg, check seq+size from chunks
///If size < chunklen then last chunk : GOTO chunklen*seq set chunk with len size
//GOTO chunklen*seq, set the chunk with len chunklen
#include <stdio.h>
#include <stdint.h>
int main(int argc, char **argv)
{
    FILE *OUT = fopen("OUT", "wb"),*fp;
    char pth[64],buf[512];
    uint16_t seq,size,chnks,n=0,plen;
    uint32_t ofs;
    fp = fopen(argv[1], "rb");
	
	check:	
        fread(&seq, 1, 2, fp);
	if((seq & 0x8000)){
	chnks = seq&0x7fff;
	fread(&seq, 1, 2, fp);
	plen = seq&0x7fff;
	}else goto check;

          while(n<chnks){
	  if(fread(&seq, 1, 2, fp) == 0)break;
          fread(&size, 1, 2, fp);
          fread(buf, 1, size, fp);
          ofs = seq * plen;
	  fseek(OUT,ofs, SEEK_SET);
          fwrite(buf, 1, size, OUT);
	  n+=1;
	  }

    fclose(fp);
    fclose(OUT);
    return 0;
}
