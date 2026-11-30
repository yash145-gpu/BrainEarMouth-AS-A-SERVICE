//UI
#include"types.h"
#include"cirq.c"

int main(int argc,char** argv){

uint16_t tsize = atoi(argv[3])-sizeof(Msg);
uint16_t rsize = atoi(argv[2]);
char * dirs = argv[1],path[64],rbuf[rsize];

sprintf(path,"%s/%s",dirs,"B2U");
      FILE* fb = fopen(path,"r+b");
     setvbuf(fb, NULL, _IONBF, 0);
     cirq cqr = {32,rsize,fb,0,0};

sprintf(path,"%s/%s",dirs,"U2B");
      FILE* fbw = fopen(path,"r+b");
     setvbuf(fbw, NULL, _IONBF, 0);
     cirq cqw = {32,tsize+sizeof(Msg),fbw,0,0};

printf("Started\n");

uint16_t i,j,k;
uint16_t port;

if(fork()==0){
Msg msg;
char tbuf[tsize];
char ch,c;
while(1){
printf("\n\nSelect mode\ndef : Broadcast\n@ : DM\n# : FILE\n");
ch = getchar();
while ((c = getchar()) != '\n' && c != EOF);
msg.size=0;	
switch(ch){

	case '@':
		printf("\nPort?\n");
	      	scanf(" %hu",&msg.des);
		getchar();
		msg.type = 0x81;
		fgets(tbuf+sizeof(msg),tsize,stdin);
		break;
	case '#':
		printf("\nPort?\n");
	      	scanf(" %hu",&msg.des);
		getchar();
		msg.type=FYLE;
		printf("\nFILE name\n");
		fgets(tbuf+sizeof(msg),tsize,stdin);
		break;
	default : 
		msg.type = 0x80;
		fgets(tbuf+sizeof(msg),tsize,stdin);
		break;
	}

for(int i=sizeof(Msg);i<tsize;i++){
	if(tbuf[i]=='\n'||tbuf[i]=='\0'){
	msg.size=i-sizeof(msg);
	break;
	}
}

if(msg.size>0){
//msg.src=self->port;
memcpy(tbuf,&msg,sizeof(msg));
PRD(tbuf,tsize,&cqw);
}}}

Msg msg;

while(1){
if(!GET(rbuf,rsize,&cqr)){
	usleep(10000);
}
else{
memcpy(&msg,rbuf,sizeof(msg));
fprintf(stdout,"\nSystem %u :",msg.src);
fwrite(rbuf+sizeof(msg),1,(msg.size<rsize)?msg.size:rsize,stdout);
fflush(stdout);
}

}
return 0;
}
