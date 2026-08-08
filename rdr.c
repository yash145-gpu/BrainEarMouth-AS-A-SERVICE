#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<unistd.h>

int main(int argc, char** argv){
FILE* fp = fopen(argv[1],"r");

char buf[100];
int i = 0;
while(1){
if( (i=fread(buf,1,100,fp)) == 0){
	sleep(1);
	clearerr(fp);
}
else{
buf[i-1]='\0';
if(strcmp(buf,"hello")==0)printf("H E L O");
else 
if(strcmp(buf,"hiiii")==0)printf("H I I I");
else
if(strcmp(buf,"byeee")==0){printf("BBYEE");break;}
printf("\n%s	%d\n",buf,i);
memset(buf,0,i);
}

}

printf("EXIT\n");
return 0;
}

