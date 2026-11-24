#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <string.h>
#include "types.h"

int main(int argc, char** argv)
{
    size_t bsize= (size_t)atoi(argv[2]);
    char* dirs=argv[1],buf[bsize],path[100];
    sprintf(path,"%s/%s",dirs,"B2M");
      FILE* fb = fopen(path,"r+b");
     setvbuf(fb, NULL, _IONBF, 0);
     cirq cq = {32,bsize,fb,0,0};



int sockfd,i;
if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0)
  {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in   receiverAddr;
  	memset(&receiverAddr, 0, sizeof(receiverAddr));
 	receiverAddr.sin_family = AF_INET;
  	receiverAddr.sin_addr.s_addr = INADDR_ANY;

Msg msg;
while(1){
	if(!GET(buf,bsize,&cq))usleep(10000);
	else{
	memcpy(&msg,buf,sizeof(msg));
        receiverAddr.sin_port = htons(msg.des);
        sendto(sockfd, (const char *)buf, msg.size+sizeof(msg), 0, (const struct sockaddr *) &receiverAddr, sizeof(receiverAddr));
	}
 
 
  }

close(sockfd);
  return 0;
}


