#include <nitro/types.h>
#include <w41/ssl.h>

#pragma thumb on

void MI_CpuCopy8(const void *src, void *dst, u32 n);
s32 memcmp(const void *a, const void *b, u32 n);
void purge_session(W41Ssl *s);

void rcv_server_hello(W41Ssl *s, u8 *m) {
    u32 len;
    u8 had;
    MI_CpuCopy8(m + 2, s->srand, 0x20);
    m += 0x22;
    len = *m++;
    had = s->has_sess;
    if (had != 0 && len == 0x20 && memcmp(s->sessid, m, 0x20) == 0) {
        s->resumed = 1;
    } else {
        if (had != 0) purge_session(s);
        if (len == 0) {
            s->has_sess = 0;
        } else {
            MI_CpuCopy8(m, s->sessid, 0x20);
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
