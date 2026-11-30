#include<sys/socket.h>
#include<netinet/in.h>
#include"types.h"
#include"cirq.c"

int main(int argc,char* argv[]){
    
    int bsize= atoi(argv[3]);
    char* dirs=argv[1],path[100];
    sprintf(path,"%s/%s",dirs,"E2B");
    FILE* fbw = fopen(path,"r+b");
    setvbuf(fbw, NULL, _IONBF, 0);
     cirq cq = {32,bsize,fbw,0,0};

    unsigned char buf[bsize];
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
     struct sockaddr_in ear = {AF_INET, htons(atoi(argv[2])), INADDR_ANY};
    bind(sockfd, ( struct sockaddr*)&ear, sizeof(ear));
    struct  sockaddr_in socaddr;
   socklen_t lt = sizeof(socaddr);
    int n;
    while(1)
    {
	n=recvfrom(sockfd, buf, bsize, 0, (struct sockaddr*)&socaddr, &lt);
	if(n>0){
	PRD(buf,bsize,&cq);
	memset(buf, 0, bsize);
	}
	    if(getppid() == 1) _exit(0);
    }
return 0;
}

