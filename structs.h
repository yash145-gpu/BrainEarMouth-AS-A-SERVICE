#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct {
    uint16_t port;
    uint16_t tx;
    uint16_t rx;
    uint16_t seqt;
    uint16_t seqr;
}System;

typedef struct{
    uint16_t seq;
    uint16_t src;
    uint16_t des;
    uint16_t size;
} Msg;


typedef struct{
    uint8_t type;
    uint16_t size;
} __attribute__((packed)) Msgtype;

typedef struct{
    uint16_t src;
    uint16_t size;
}Meta;

