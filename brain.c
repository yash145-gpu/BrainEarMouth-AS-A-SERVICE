//B
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<unistd.h>
#include<signal.h>
#include<stdint.h>

#define bsize 100

struct system{
uint16_t port;
uint16_t trc;
uint16_t rvc;
uint16_t tseq,rseq;
};

struct chunk{
uint16_t meta;
uint16_t size;
unsigned char* payload;
};

int main(int argc, char** argv){

	if(argc < 6)return -1;

struct system this = {atoi(argv[2]),atoi(argv[4]),atoi(argv[5]),0,0};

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

char buf[bsize];
int i = 0;
int j = 0;
while(1){
if( (i=fread(buf,1,bsize,fe)) == 0){
	clearerr(fe);
}
else{
buf[i]='\0';
fprintf(fwu,"%s",buf);
fflush(fwu);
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
usleep(1000);
}
}

return 0;
}
