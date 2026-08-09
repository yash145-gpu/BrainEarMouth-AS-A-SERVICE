//UI
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include <unistd.h>
#define bsize 100
int main(int argc,char** argv){
char * dirs = argv[1];
char path[32];
sprintf(path,"%s/%s",dirs,"B2U");
FILE* fb = fopen(path,"r");

sprintf(path,"%s/%s",dirs,"U2B");
FILE* fbw = fopen(path,"a");

printf("Started\n");

int i,j;
int r = fork();

if(r==0){
char rbuf[bsize];
while(1){
scanf("%s",rbuf);
j=strlen(rbuf);
if(j>0){
fwrite(rbuf,1,j,fbw);
        fflush(fbw);

}
}
}

char buf[bsize];

while(1){

if( (i=fread(buf,1,bsize,fb)) == 0){
        clearerr(fb);
}
else{
buf[i+1]='\0';
fprintf(stdout,"\nMsg :%s\n",buf);
fflush(stdout);
}

}

return 0;
}

