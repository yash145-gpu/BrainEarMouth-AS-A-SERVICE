//M
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>


int main(int argc, char** argv)
{
  char* dirs=argv[1];
    char path[32];
    sprintf(path,"%s/%s",dirs,"B2M");
    FILE* fb = fopen(path,"r");

  
  int sockfd;
  char buf[100];
  struct sockaddr_in   receiverAddr;
  if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0)
  {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  memset(&receiverAddr, 0, sizeof(receiverAddr));
  receiverAddr.sin_family = AF_INET;
  receiverAddr.sin_port = htons(atoi(argv[2]));
  receiverAddr.sin_addr.s_addr = INADDR_ANY;
  int i;
  while(1){
	  if( (i=fread(buf,1,100,fb)) == 0){
	clearerr(fb);
	usleep(100);
}
else{
buf[i-1]='\0';
sendto(sockfd, (const char *)buf, strlen(buf), 0, (const struct sockaddr *) &receiverAddr, sizeof(receiverAddr));
if(strcmp(buf,"bye")==0){break;}
}
}
  close(sockfd);
  return 0;
}


