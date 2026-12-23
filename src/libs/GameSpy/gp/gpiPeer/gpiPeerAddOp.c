#include <nitro/types.h>

#pragma thumb on

typedef struct UnkNode_020a99f8 {
    u8 pad0[0xc];
    struct UnkNode_020a99f8 *next;
} UnkNode_020a99f8;

typedef struct {
    u8 pad0[0x40];
    UnkNode_020a99f8 *head;
    UnkNode_020a99f8 *first;
    UnkNode_020a99f8 *last;
} UnkList_020a99f8;

extern char data_02110fac[];
extern char data_02110fc8[];

void gsDebugFormat(int a, int b, int c, const char *fmt, ...);

void gpiPeerAddOp(UnkList_020a99f8 *l, UnkNode_020a99f8 *n) {
    if (l == 0 || n == 0) {
        gsDebugFormat(1, 4, 2, data_02110fac);
        return;
    }
    if (l->head == 0) {
        l->first = n;
        l->last = n;
        l->head = n;
    } else {
        if (l->first == l->last) {
            l->first->next = n;
        } else {
            l->last->next = n;
        }
        l->last = n;
    }
    gsDebugFormat(1, 4, 8, data_02110fc8);
}

#pragma thumb reset
