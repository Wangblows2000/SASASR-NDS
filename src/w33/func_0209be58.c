#include <nitro/types.h>

#pragma thumb on

typedef struct W33Poll {
    s32 fd;
    s16 events;
    s16 revents;
} W33Poll;

s32 func_020b8ed8(W33Poll *p, s32 n, u64 timeout);

s32 func_0209be58(s32 s, BOOL *rd, BOOL *wr, BOOL *ex) {
    W33Poll p;
    s32 r;
    p.fd = s;
    p.events = 0;
    if (rd != NULL) {
        p.events |= 1;
    }
    if (wr != NULL) {
        p.events |= 8;
    }
    p.revents = 0;
    r = func_020b8ed8(&p, 1, 0);
    if (r < 0) {
        return -1;
    }
    if (rd != NULL) {
        if (r > 0 && (p.revents & 0x41)) {
            *rd = 1;
        } else {
            *rd = 0;
        }
    }
    if (wr != NULL) {
        if (r > 0 && (p.revents & 8)) {
            *wr = 1;
        } else {
            *wr = 0;
        }
    }
    if (ex != NULL) {
        if (r > 0 && (p.revents & 0x20)) {
            *ex = 1;
        } else {
            *ex = 0;
        }
    }
    return r;
}

#pragma thumb reset
