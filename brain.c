#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include "structs.h"

int main(int argc, char *argv[]){

  System self = {(uint16_t)atoi(argv[2]),(uint16_t)atoi(argv[3]),
                (uint16_t)atoi(argv[4])};

  unsigned char rbuf[self.rx];
  unsigned char tbuf[self.tx];

  char *dirs = argv[1], path[32];
  sprintf(path, "%s/%s", dirs, "E2B");
  FILE *fe = fopen(path, "rb");
  sprintf(path, "%s/%s", dirs, "U2B");
  FILE *fu = fopen(path, "rb");
  sprintf(path, "%s/%s", dirs, "B2U");
  FILE *fwu = fopen(path, "ab");
  sprintf(path, "%s/%s", dirs, "B2M");
  FILE *fwm = fopen(path, "ab");

  char *eargs[] = {"ear.c", argv[1],argv[2],argv[4], NULL};
  char *margs[] = {"mouth.c", argv[1], argv[3], NULL};
  char *uargs[] = {"ui.c", argv[1],argv[4],argv[3], NULL};

  if(fork()== 0)execv("./ear", eargs);
  if(fork()== 0)execv("./mouth", margs);
  if(fork()== 0)execv("./ui", uargs);

  FILE *fp = fopen(argv[5], "r");
  System s[16];
  int si = 0;
  while(fscanf(fp, "%hu %hu %hu", &s[si].port, &s[si].tx, &s[si].rx)== 3){
    if(s[si].port == self.port)continue;
    s[si].tx =(s[si].tx < self.rx)? s[si].tx : self.rx;
    s[si].rx =(s[si].rx < self.tx)? s[si].rx : self.tx;
    s[si].seqt = 0;
    s[si].seqr = 0;
    si++;
  }
  fclose(fp);

  Msg m;

  int i, j;
  while (1) {
    
    if((i = fread(&m, 2, 4, fe)) == 0){
	clearerr(fe);
	usleep(5000);
    }
    else if(m.seq & 0x8000){
        for (int z=0;z<si;z++){
          if(s[z].port == m.src){
        	s[z].seqr += 1;
		i = fread(rbuf, 1, m.size, fe);
        	fwrite(&m.src, 1, 2, fwu);
        	fwrite(rbuf, 1, i, fwu);
        	fflush(fwu);
            break;
         }}
       }
   

    if((j = fread(tbuf, 1, self.tx, fu)) == 0){
	clearerr(fu);
	usleep(5000);
    }
    else {
	m.src = self.port;
        m.seq = 0x8000;
      
    if (tbuf[0] == 'p'){
       for(i = 1;i<6;i++){
	if(tbuf[i]==':'){
	tbuf[i] = '\0';
        m.des = atoi(&tbuf[1]);
        m.size = j-(i+1);
	break;}
      }

        for (int z = 0; z < si; z++){
          if (s[z].port == m.des) {
	  m.seq |= s[z].seqt += 1;
          fwrite(&m, 1, sizeof(m), fwm);
          fwrite(tbuf + (j - m.size), 1, m.size, fwm);
          fflush(fwm);
	  break;
          }}
        
      } 
      else if (tbuf[0] == '@'){
          m.size = j - 1;
	  for (int z = 0; z < si; z++){
          m.des = s[z].port;
          m.seq |= s[z].seqt += 1;
          if (m.size > s[z].rx)m.size = s[z].rx;
          fwrite(&m, 1, sizeof(m), fwm);
          fwrite(tbuf+1, 1, m.size, fwm);
          fflush(fwm);
        }}
    }

  }

  return 0;
}
