#include<stdio.h>
#include<stdlib.h>
#include<sys/socket.h>
#include <netinet/in.h>
int main(int argc,char* argv[]){
    
    int bsize= atoi(argv[3]);
    char* dirs=argv[1],path[64];
    sprintf(path,"%s/%s",dirs,"E2B");
    FILE* fbw = fopen(path,"a");
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    struct sockaddr_in ear = {AF_INET, htons(atoi(argv[2])), INADDR_ANY};
    bind(sockfd, (struct sockaddr*)&ear, sizeof(ear));
    struct sockaddr_in socaddr;
    socklen_t lt = sizeof(socaddr);
    int n;
    char buf[bsize];
    while(1){
	n=recvfrom(sockfd, buf, bsize, 0, (struct sockaddr*)&socaddr, &lt);
	if(n>0){
	fwrite(buf,1,n,fbw);
	fflush(fbw);
	}
    }
return 0;
}

