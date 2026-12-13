#include <nitro/types.h>
#include <w41/ssl.h>

#pragma thumb on

void func_020d5208(const void *src, void *dst, u32 n);
s32 func_020e1324(const void *a, const void *b, u32 n);
void func_020bca00(W41Ssl *s);

void func_020bd3bc(W41Ssl *s, u8 *m) {
    u32 len;
    u8 had;
    func_020d5208(m + 2, s->srand, 0x20);
    m += 0x22;
    len = *m++;
    had = s->has_sess;
    if (had != 0 && len == 0x20 && func_020e1324(s->sessid, m, 0x20) == 0) {
        s->resumed = 1;
    } else {
        if (had != 0) func_020bca00(s);
        if (len == 0) {
            s->has_sess = 0;
        } else {
            func_020d5208(m, s->sessid, 0x20);
            s->has_sess = 1;
        }
        s->resumed = 0;
    }
    m += len;
    s->cipher = (m[0] << 8) + m[1];
    switch (*(volatile u16 *)&s->cipher) {
    default:
        s->state = 9;
        break;
    case 4:
    case 5:
        s->state = 2;
        break;
    }
}

#pragma thumb reset
