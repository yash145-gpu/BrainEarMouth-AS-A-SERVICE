//UI
#include"structs.h"
int main(int argc,char** argv){

uint16_t tsize = atoi(argv[3]);
uint16_t rsize = atoi(argv[2]);
char * dirs = argv[1],path[64],rbuf[rsize];

sprintf(path,"%s/%s",dirs,"B2U");
FILE* fb = fopen(path,"rb");
sprintf(path,"%s/%s",dirs,"U2B");
FILE* fbw = fopen(path,"ab");
printf("Started\n");
uint16_t i,j,k;

if(fork()==0){
Msgtype mt;
char tbuf[tsize];
char ch,c;
while(1){
printf("\n\nSelect mode\ndef : Broadcast\n@ : DM\n");
ch = getchar();
while ((c = getchar()) != '\n' && c != EOF);
mt.size=0;	
switch(ch){

	case '@': printf("\nPort\n");
		uint16_t port;
	      	scanf(" %hu",&port);
		getchar();
		mt.type=0x81;
		fgets(tbuf,tsize,stdin);
		for(int i=0;i<tsize;i++){
			if(tbuf[i]=='\n'){
			   mt.size=i;
			   break;
			}
		}
		if(!(mt.size<=1)){
		fwrite(&mt,sizeof(mt),1,fbw);
		fwrite(&port,2,1,fbw);
		}
		break;
	
	default : 
		fgets(tbuf,tsize,stdin);
		for(int i=0;i<tsize;i++){
			if(tbuf[i]=='\n'){
			   mt.size=i;
			   break;
			}
		}
		printf("\n%u\n",mt.size);
		mt.type = 0x80;
		if(!(mt.size<=1))fwrite(&mt,sizeof(mt),1,fbw);
		break;

	}

if(mt.size>1){
fwrite(tbuf,1,mt.size,fbw);
fflush(fbw);
}}}

uint16_t meta[2];

while(1){
if((i=fread(meta,2,2,fb)) != 2){
	clearerr(fb); 
	usleep(5000);
}
else{
int n = fread(rbuf,1,(meta[1]<rsize)?meta[1]:rsize,fb);
fprintf(stdout,"\nSystem %u :",meta[0]);
fwrite(rbuf,1,n,stdout);
fflush(stdout);
}

}
return 0;
}

