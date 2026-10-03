#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include "structs.h"

int main(int argc, char** argv)
{
	uint16_t bsize= (uint16_t)atoi(argv[2]);
  char* dirs=argv[1],buf[bsize],path[32];
    sprintf(path,"%s/%s",dirs,"B2M");
  FILE* fb = fopen(path,"rb");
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

Msg m;
while(1){
    if((i=fread(&m, 1, sizeof(m), fb)) == 0){
        clearerr(fb);
        usleep(5000);
    }
    else{
        receiverAddr.sin_port = htons(m.des);
        for(i=0; i<sizeof(m); i++){
            buf[i] = *((unsigned char*)&m+i);
        }
        i += fread(buf+sizeof(m),1, m.size, fb); 
        sendto(sockfd, (const char *)buf, i, 0, (const struct sockaddr *) &receiverAddr, sizeof(receiverAddr));
    }
  }

close(sockfd);
  return 0;
}


