typedef struct {
    uint16_t port;
    uint16_t tx;
    uint16_t rx;
    uint16_t seqt;
    uint16_t seqr;
}System;

typedef struct {
    uint16_t seq;//1bit reserved
    uint16_t src;
    uint16_t des;
    uint16_t size;
}Msg;
