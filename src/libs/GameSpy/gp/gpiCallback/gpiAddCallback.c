#include <nitro/types.h>

#pragma thumb on

extern char data_02110438[];
void gpiSetErrorString(void *p, const char *msg);
void *gsimalloc(u32 size);

typedef struct { u32 a; u32 b; } Pair_020a5e08;

typedef struct Node_020a5e08 {
    Pair_020a5e08 h;
    void *ctx;
    s32 type;
    u32 id;
    struct Node_020a5e08 *next;
} Node_020a5e08;

int gpiAddCallback(u8 **p, Pair_020a5e08 h, void *ctx, u8 *it, s32 type) {
    u8 *o = *p;
    Node_020a5e08 *n = gsimalloc(0x18);
    if (n == 0) {
        gpiSetErrorString(p, data_02110438);
        return 1;
    }
    n->h = h;
    n->ctx = ctx;
    n->id = it ? *(u32 *)(it + 0x18) : 0;
    n->type = type;
    n->next = 0;
    if (*(Node_020a5e08 **)(o + 0x5d8) == 0)
        *(Node_020a5e08 **)(o + 0x5d8) = n;
    if (*(Node_020a5e08 **)(o + 0x5dc) != 0)
        (*(Node_020a5e08 **)(o + 0x5dc))->next = n;
    *(Node_020a5e08 **)(o + 0x5dc) = n;
    return 0;
}

#pragma thumb reset
