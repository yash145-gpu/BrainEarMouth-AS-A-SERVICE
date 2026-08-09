//E
#include<stdio.h>
#include<stdlib.h>
#include<sys/socket.h>
#include <netinet/in.h>
#define bsize 100
int main(int argc,char* argv[]){
    char* dirs=argv[1];
    char path[32];
    sprintf(path,"%s/%s",dirs,"E2B");
    FILE* fbw = fopen(path,"a");
 
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    struct sockaddr_in ear = {AF_INET, htons(atoi(argv[2])), INADDR_ANY};
    bind(sockfd, (struct sockaddr*)&ear, sizeof(ear));
    
    struct sockaddr_in c;
    socklen_t l = sizeof(c);
    int n;
    char buf[bsize];
    while(1) {
	n=recvfrom(sockfd, buf, sizeof(buf), 0, (struct sockaddr*)&c, &l);
	if(n>0){
	fwrite(buf,1,n,fbw);
	fflush(fbw);
	}
    }

return 0;
}

