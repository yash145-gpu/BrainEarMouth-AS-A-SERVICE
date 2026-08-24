#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <dirent.h>
int main(int argc, char **argv)
{
    DIR *dr = opendir(argv[1]);
    FILE *MOAB = fopen("MOAB", "wb"),*fp;
    struct dirent *de;
    char pth[64],buf[512];
    uint16_t seq,size;
    uint32_t ofs;
    while ((de = readdir(dr)) != NULL){
        if (!strcmp(de->d_name, ".") || !strcmp(de->d_name, ".."))continue;
        sprintf(pth,"%s/%s",argv[1], de->d_name);
        fp = fopen(pth, "rb");
        fread(&seq, 1, 2, fp);
        if((seq & 0x8000)){
        fread(&seq, 1, 2, fp);
        fread(buf, 1, seq, fp);
        buf[seq] = '\0';
        seq = (uint16_t)atoi(buf);
	fseek(fp,2,SEEK_CUR); 
        fread(&size, 1, 2, fp);
        ofs = seq * size;
	fseek(MOAB,ofs, SEEK_SET);
        seq = fread(buf, 1, size, fp);
        fwrite(buf, 1, seq, MOAB);
        }}
    fclose(fp);
    fclose(MOAB);
    closedir(dr);
    return 0;
}
