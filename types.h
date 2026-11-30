#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define BRD 0x80
#define UNI 0x81
#define CHUNK 0x82
#define ACK 0x83
#define HDR 0x84
#define UMSG 0x85
#define SENT1 0x86
#define NEWF 0x88
#define FYLE 0x99
#define RECV1 0x91
#define HdrAck 0xFFFF
#define BitMAck 0xFFFE

typedef struct {
    uint16_t port;
    uint16_t tx;
    uint16_t rx;
    size_t ID;
}System;
System * self;

typedef struct{
    uint8_t type;
    size_t id;
    uint16_t src;
    uint16_t des;
    uint16_t seq;
    uint16_t size;
}Msg;

static uint64_t now;
