//UI
#include<stdio.h>
#include<stdint.h>
#include<string.h>
#include<stdlib.h>
#include <unistd.h>
int main(int argc,char** argv){

uint16_t tsize = atoi(argv[3]);
uint16_t rsize = atoi(argv[2]);
char * dirs = argv[1],path[32],buf[tsize];

sprintf(path,"%s/%s",dirs,"B2U");
FILE* fb = fopen(path,"rb");
sprintf(path,"%s/%s",dirs,"U2B");
FILE* fbw = fopen(path,"ab");
printf("Started\n");
uint16_t i,j,k,sndr;

if(fork()==0){
char rbuf[rsize];
while(1){
fgets(rbuf,rsize-8,stdin);
j = strlen(rbuf);
//
if(j>0){
fwrite(rbuf,1,j,fbw);
        fflush(fbw);
}}}

while(1){
if((i=fread(&sndr,1,2,fb)) == 0)clearerr(fb);
else{
k=fread(buf,1,tsize-2,fb);
buf[k]='\0';
fprintf(stdout,"\nSystem %u :%s\n",sndr,buf);
fflush(stdout);
}}
return 0;
}

