#include <nitro/types.h>
#include "w42/vramblk.h"

#pragma thumb on
void func_020c0ca4(W42VBlk **list, W42VBlk **free) {
    W42VBlk *b = *list;
    W42VRegion r;
    while (b != NULL) {
        r.start = b->start;
        r.end = b->start + b->size;
        if (func_020c0aa0(list, free, &r)) {
            b->start = r.start;
            b->size = r.end - r.start;
            b = *list;
        } else {
            b = b->next;
        }
    }
}
#pragma thumb reset
