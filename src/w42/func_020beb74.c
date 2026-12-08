#include <nitro/types.h>

typedef struct {
    u8 pad0[0x455];
    u8 state;
} UnkSsl_020beb74;

typedef struct {
    u8 pad0[0xc];
    UnkSsl_020beb74 *ssl;
} UnkConn_020beb74;

s32 func_020bdd04(UnkSsl_020beb74 *s, u8 *buf);
void func_020bb8b0(u8 *buf, s32 n, s32 a, s32 b, UnkConn_020beb74 *c);

#pragma thumb on
void func_020beb74(UnkConn_020beb74 *c) {
    UnkSsl_020beb74 *s = c->ssl;
    u8 buf[0x1c];
    if (s->state == 8) {
        buf[0] = 0x15;
        buf[1] = 3;
        buf[2] = 0;
        buf[3] = 0;
        buf[4] = 2;
        buf[5] = 1;
        buf[6] = 0;
        func_020bb8b0(buf, func_020bdd04(s, buf), 0, 0, c);
    }
    s->state = 0;
}
#pragma thumb reset
