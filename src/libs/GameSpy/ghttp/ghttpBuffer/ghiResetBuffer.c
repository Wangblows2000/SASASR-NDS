#include <nitro/types.h>
#include <w34/gbuf.h>

#pragma thumb on

void ghiResetBuffer(W34GBuf *b) {
    b->len = 0;
    b->pos = 0;
    if (b->readOnly == 0) {
        b->data[0] = 0;
    }
}

#pragma thumb reset
