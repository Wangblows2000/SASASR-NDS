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

void *func_0209c67c(u32 size);
void func_0209c69c(void *p);
void func_020abe88(void *p, const char *msg);
int func_020aa2f4(u8 **p, Node_020ab950 *n);
void func_020a8c10(u8 **p, Node_020ab950 *n);

int func_020ab950(u8 **p) {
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
        arr = func_0209c67c(cnt * 4);
        if (arr == 0) {
            func_020abe88(p, data_021110dc);
            return 1;
        }
        for (q = *(Node_020ab950 **)(o + 0x5c4); q != 0; q = q->next) {
            if (q->f0 == 3 && q->f14 != 5 && q->s->f140 == 0) {
                arr[n++] = q;
                q->s->f140 = 1;
            }
        }
        for (i = 0; i < n; i++) {
            r = func_020aa2f4(p, arr[i]);
            if (r != 0)
                arr[i]->f1c = r;
        }
        for (i = 0; i < n; i++) {
            Sock_020ab950 *s = arr[i]->s;
            s->f140 = 0;
            if (s->f144 != 0)
                func_020a8c10(p, arr[i]);
        }
        func_0209c69c(arr);
    }
    return 0;
}

#pragma thumb reset
