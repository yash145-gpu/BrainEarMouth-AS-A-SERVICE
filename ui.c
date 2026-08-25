//UI
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include <unistd.h>
#define bsize 100
int main(int argc,char** argv){
char * dirs = argv[1],path[32],buf[bsize],rbuf[bsize];

sprintf(path,"%s/%s",dirs,"B2U");
FILE* fb = fopen(path,"rb");
sprintf(path,"%s/%s",dirs,"U2B");
FILE* fbw = fopen(path,"ab");
printf("Started\n");
int i,j,r = fork();

if(r==0){
while(1){
fgets(rbuf,bsize,stdin);
j = strlen(rbuf);
if(j>0){
fwrite(rbuf,1,j,fbw);
        fflush(fbw);
}}}

while(1){
if((i=fread(buf,1,bsize,fb)) == 0)clearerr(fb);
else{
buf[i]='\0';
fprintf(stdout,"\nMsg :%s\n",buf);
fflush(stdout);
}}
return 0;
}

