#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    void *list;
} UnkStruct_020b4034;

typedef struct {
    u32 key;
    s32 type;
} UnkEnt_020b4034;

int func_0209ae5c(void *l);
UnkEnt_020b4034 *func_0209ae60(void *l, int i);
int func_020b3860(u8 *s, int n);

BOOL func_020b4034(UnkStruct_020b4034 *o, u8 *p, int n) {
    int cnt = func_0209ae5c(o->list);
    int i;
    for (i = 0; i < cnt; i++) {
        switch (func_0209ae60(o->list, i)->type) {
        case 1:
            p += 1;
            n -= 1;
            break;
        case 2:
            p += 2;
            n -= 2;
            break;
        case 0: {
            u8 c;
            int r;
            if (n < 1) {
                return FALSE;
            }
            c = *p;
            p++;
            n--;
            if (c == 0xff) {
                r = func_020b3860(p, n);
                if (r == -1) {
                    return FALSE;
                }
                p += r;
                n -= r;
            }
            break;
        }
        default:
            return FALSE;
        }
        if (n < 0) {
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset
