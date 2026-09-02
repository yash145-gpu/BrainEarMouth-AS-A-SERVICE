#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<unistd.h>
#include <signal.h>
#define bsize 100
int main(int argc, char** argv){

char* dirs=argv[1],path[32];

sprintf(path,"%s/%s",dirs,"E2B");
FILE* fe = fopen(path,"rb");
sprintf(path,"%s/%s",dirs,"U2B");
FILE* fu = fopen(path,"rb");
sprintf(path,"%s/%s",dirs,"B2U");
FILE* fwu = fopen(path,"ab");
sprintf(path,"%s/%s",dirs,"B2M");
FILE* fwm = fopen(path,"ab");

char *eargs[] = {"ear.c",argv[1],argv[2], NULL}; 
char *margs[] = {"mouth.c",argv[1],argv[3], NULL}; 
char *uargs[] = {"ui.c",argv[1], NULL}; 
char buf[bsize];
int i = 0,j = 0;
int ear = fork();
if(ear==0){
execv("./ear",eargs);
}
int mouth = fork();
if(mouth==0){
execv("./mouth",margs);
}
int ui = fork();
if(ui==0){
execv("./ui",uargs);
}

while(1){
if((i=fread(buf,1,bsize,fe)) == 0)clearerr(fe);
else{
fwrite(buf,1,i,fwu);
fflush(fwu);
}

if((j=fread(buf,1,bsize,fu)) == 0)clearerr(fu);
else{
fwrite(buf,1,j,fwm);
fflush(fwm);
}

if(!(i&j))usleep(5000);
}
return 0;
}
