#include <time.h>

struct timespec ts;

void post(Txlist * node,cirq* cqmw);
static void sendBitmapAck(Rxlist *r, cirq *cqmw);

static inline void tick(void)
{
    clock_gettime(CLOCK_MONOTONIC, &ts);
    now = (uint64_t)ts.tv_sec * 1000ULL + (uint64_t)ts.tv_nsec / 1000000ULL;
}

void checklists(cirq* cqmw)
{
    tick();
    for (Txlist *t = TxlistChain.head; t; t = t->next) {
        if ((t->status == HDR || t->status == SENT1) && (now - t->TS > 8000)) {
            post(t, cqmw);
            t->TS = now;
        }
    }

    for (Rxlist *r = RxlistChain.head; r; r = r->next) {
        if (r->status == RECV1 && now - r->TS > 3000) {
            sendBitmapAck(r, cqmw);
            r->TS = now;
        }
    }
}


