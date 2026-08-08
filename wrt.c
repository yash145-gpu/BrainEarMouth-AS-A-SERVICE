#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>

int main(int argc,char* argv[]){
FILE* fp = fopen(argv[1],"w");
char *msg[2]={"hello\n","hiiii\n"};
int i=0;
while(1){
fwrite(msg[i^=1],1,6,fp);
fflush(fp);
sleep(2);
}

return 0;
}

