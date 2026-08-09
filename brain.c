//B
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<unistd.h>
#include <signal.h>
#define bsize 100
int main(int argc, char** argv){
if(argc < 4)return -1;
char* dirs=argv[1];
char path[32];

sprintf(path,"%s/%s",dirs,"E2B");
FILE* fe = fopen(path,"r");

sprintf(path,"%s/%s",dirs,"U2B");
FILE* fu = fopen(path,"r");


sprintf(path,"%s/%s",dirs,"B2U");
FILE* fwu = fopen(path,"a");

sprintf(path,"%s/%s",dirs,"B2M");
FILE* fwm = fopen(path,"a");


char *eargs[] = {"ear.c",argv[1],argv[2], NULL}; 
char *margs[] = {"mouth.c",argv[1],argv[3], NULL}; 
char *uargs[] = {"ui.c",argv[1], NULL}; 
char buf[bsize];
int i = 0;
int j = 0;

int ear = fork();
if(ear==0){
execv("./ear",eargs);
return 0;
}

int mouth = fork();
if(mouth==0){
execv("./mouth",margs);
return 0;
}

int ui = fork();
if(ui==0){
execv("./ui",uargs);
return 0;
}

while(1){
if( (i=fread(buf,1,bsize,fe)) == 0){
	clearerr(fe);
}
else{
buf[i]='\0';
fprintf(fwu,"%s",buf);
fflush(fwu);
if(strcmp(buf,"bye")==0 || strcmp(buf,"bbye")==0){
fprintf(fwm,"%s","bbye");
fflush(fwm);
usleep(100);
kill(0,SIGTERM);
}
}

if( (j=fread(buf,1,bsize,fu)) == 0){
	clearerr(fu);
}
else{
buf[j]='\0';
fprintf(fwm,"%s",buf);
fflush(fwm);
}

if(!(i|j)){
usleep(100);
}
}

return 0;
}
