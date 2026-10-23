#include "structs.h"

#define FOpenPath(file, dir, path, mode)(sprintf((path), "%s/%s", (dir), (file)), fopen((path), (mode)))

int main(int argc, char *argv[]){

  System self = {(uint16_t)atoi(argv[2]), (uint16_t)atoi(argv[3]),
                 (uint16_t)atoi(argv[4])};
  System srvs[32];
  uint16_t nsys = 0;

  unsigned char rbuf[self.rx], tbuf[self.tx];
  char *dirs = argv[1], path[64];

  FILE *fe = FOpenPath("E2B", dirs, path, "rb");
  FILE *fu = FOpenPath("U2B", dirs, path, "rb");
  FILE *fwu = FOpenPath("B2U", dirs, path, "ab");
  FILE *fwm = FOpenPath("B2M", dirs, path, "ab");

  char *eargs[] = {"ear.c", argv[1], argv[2], argv[4], NULL};
  char *margs[] = {"mouth.c", argv[1], argv[3], NULL};
  char *uargs[] = {"ui.c", argv[1], argv[4], argv[3], NULL};
  if (fork()== 0)execv("./ear", eargs);
  if (fork()== 0)execv("./mouth", margs);
  if (fork()== 0)execv("./ui", uargs);

  FILE *fp = fopen(argv[5], "r");
  while (fscanf(fp, "%hu %hu %hu", &srvs[nsys].port, &srvs[nsys].tx,
                &srvs[nsys].rx)== 3){
    if (srvs[nsys].port == self.port)continue;
    srvs[nsys].tx = (srvs[nsys].tx < self.rx)? srvs[nsys].tx : self.rx;
    srvs[nsys].rx = (srvs[nsys].rx < self.tx)? srvs[nsys].rx : self.tx;
    srvs[nsys].seqt = 0;
    srvs[nsys].seqr = 0;
    nsys++;
  }
  fclose(fp);

  Msg msg;
  Meta meta;
  uint16_t i, brd, offset;
  int seen;
  while (1){

    if ((i = fread(&msg, 2, 4, fe))!= 4){
      clearerr(fe);
      usleep(5000);
    } else if (msg.seq & 0x8000){
      seen = 0;
      for (i = 0; i < nsys; i++){
        if (srvs[i].port == msg.src){
          if (srvs[i].seqr < (msg.seq & 0x7fff))srvs[i].seqr = (msg.seq & 0x7fff);
          else seen = 1;
        }
      }

      if(seen)fseek(fe, msg.size, SEEK_CUR);
      else {
	offset=0;
        if (msg.size > self.rx)offset = msg.size - self.rx;

        i = fread(rbuf, 1, (msg.size < self.rx)? msg.size : self.rx, fe);
        meta.src = msg.src;
	meta.size=i;
        fwrite(&meta, 4, 1, fwu);
        fwrite(rbuf, 1, i, fwu);
        fflush(fwu);
        if (offset)fseek(fe, offset, SEEK_CUR);
      }
      // ACK
      msg.des = msg.src;
      msg.src = self.port;
      msg.seq &= 0x7fff;
      msg.size = 0;
      fwrite(&msg, sizeof(msg), 1, fwm);
      fflush(fwm);
      // ACK
    }

    Msgtype mt;
    if ((i = fread(&mt, sizeof(mt), 1, fu))== 0){
      clearerr(fu);
      usleep(5000);
    } else {
      brd = 1;

      if (mt.type == 0x81){
        brd = 0;
        fread(&msg.des, 2, 1, fu);
      }

      msg.src = self.port;
      msg.size = fread(tbuf, 1, mt.size, fu);

      Msg ack;
      for (i = 0; i < nsys; i++){
        if (brd || srvs[i].port == msg.des){
          msg.des = srvs[i].port;
          msg.seq = 0x8000 | (srvs[i].seqt += 1);

          long pos = ftell(fe);
          int ok = 0;
          // ACK
          for (int t = 0; t < 5 && !ok; t++){
            fwrite(&msg, 1, sizeof(msg), fwm);
            fwrite(tbuf, 1, (msg.size < srvs[i].rx)? msg.size : srvs[i].rx,
                   fwm);
            fflush(fwm);

            for (int j = 0; j < 5; j++){
              clearerr(fe);
              usleep(10000);
              while (!ok && fread(&ack, sizeof(ack), 1, fe)== 1){
                if (ack.seq == (msg.seq & 0x7fff)&& ack.src == msg.des)ok = 1;
                else fseek(fe, ack.size, SEEK_CUR);
              }
	    }
	  }
          fseek(fe, pos, SEEK_SET);
          // ACK
        }
      }
    }
  }

  return 0;
}
