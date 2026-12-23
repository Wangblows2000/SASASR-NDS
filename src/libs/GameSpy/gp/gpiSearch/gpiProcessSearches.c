#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x140];
    s32 f140;
    s32 f144;
} Sock_020ab950;

typedef struct Node_020ab950 {
    s32 f0;
    Sock_020ab950 *s;
    u8 pad8[0x14 - 8];
    s32 f14;
    u8 pad18[4];
    s32 f1c;
    struct Node_020ab950 *next;
} Node_020ab950;

extern char data_021110dc[];

void *gsimalloc(u32 size);
void gsifree(void *p);
void gpiSetErrorString(void *p, const char *msg);
int gpiProcessSearch(u8 **p, Node_020ab950 *n);
void gpiRemoveOperation(u8 **p, Node_020ab950 *n);

int gpiProcessSearches(u8 **p) {
    u8 *o;
    Node_020ab950 **arr;
    Node_020ab950 *q;
    s32 cnt;
    s32 n;
    s32 i;
    int r;
    o = *p;
    n = 0;
    cnt = *(s32 *)(o + 0x238);
    if (cnt > 0) {
        arr = gsimalloc(cnt * 4);
        if (arr == 0) {
            gpiSetErrorString(p, data_021110dc);
            return 1;
        }
        for (q = *(Node_020ab950 **)(o + 0x5c4); q != 0; q = q->next) {
            if (q->f0 == 3 && q->f14 != 5 && q->s->f140 == 0) {
                arr[n++] = q;
                q->s->f140 = 1;
            }
        }
        for (i = 0; i < n; i++) {
            r = gpiProcessSearch(p, arr[i]);
            if (r != 0)
                arr[i]->f1c = r;
        }
        for (i = 0; i < n; i++) {
            Sock_020ab950 *s = arr[i]->s;
            s->f140 = 0;
            if (s->f144 != 0)
                gpiRemoveOperation(p, arr[i]);
        }
        gsifree(arr);
    }
    return 0;
}

#pragma thumb reset
