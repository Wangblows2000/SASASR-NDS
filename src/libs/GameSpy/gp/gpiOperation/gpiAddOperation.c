#include <nitro/types.h>

#pragma thumb on

extern char data_02110c68[];
void gpiSetErrorString(void *p, const char *msg);
void *gsimalloc(u32 size);

typedef struct Req_020a8b54 {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
    u32 f14;
    s32 id;
    u32 f1c;
    struct Req_020a8b54 *next;
} Req_020a8b54;

int gpiAddOperation(u8 **p, u32 a, u32 b, Req_020a8b54 **out, u32 c, u32 d, u32 e) {
    u8 *o = *p;
    Req_020a8b54 *n = gsimalloc(0x24);
    if (n == 0) {
        gpiSetErrorString(p, data_02110c68);
        return 1;
    }
    n->a = a;
    n->b = b;
    n->c = c;
    n->f14 = 0;
    if (a == 0) {
        n->id = 1;
    } else {
        n->id = (*(s32 *)(o + 0x234))++;
        if (*(s32 *)(o + 0x234) < 2)
            *(s32 *)(o + 0x234) = 2;
    }
    n->f1c = 0;
    n->d = d;
    n->e = e;
    n->next = *(Req_020a8b54 **)(o + 0x5c4);
    *(Req_020a8b54 **)(o + 0x5c4) = n;
    *out = n;
    return 0;
}

#pragma thumb reset
