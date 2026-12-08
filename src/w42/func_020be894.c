#include <nitro/types.h>

typedef struct {
    u8 pad0[0x456];
    u8 f456;
    u8 pad457[0x824 - 0x457];
    u8 *buf;
    s32 len;
    s32 pos;
} UnkSsl_020be894;

typedef struct {
    u8 pad0[0xc];
    UnkSsl_020be894 *ssl;
} UnkConn_020be894;

extern void (*data_02121e1c)(void *p);

s32 func_020bdec4(u8 *dst, s32 len, UnkConn_020be894 *c);
void func_020bdf28(UnkSsl_020be894 *s, u8 *buf);
s32 func_020be1c4(UnkConn_020be894 *c);

#pragma thumb on
u8 *func_020be894(s32 *outLen, UnkConn_020be894 *c) {
    UnkSsl_020be894 *s = c->ssl;
    if (s->buf != NULL && s->f456 == 0) {
        if (func_020bdec4(s->buf + s->pos, s->len - s->pos, c) != 0) {
            data_02121e1c(s->buf);
            s->buf = NULL;
            *outLen = 0;
            return NULL;
        }
        func_020bdf28(s, s->buf);
        if (s->f456 == 0)
            s->buf = NULL;
    }
    while (s->buf == NULL) {
        if (func_020be1c4(c) == 9) {
            *outLen = 0;
            return NULL;
        }
    }
    *outLen = s->len - s->pos;
    return s->buf + s->pos;
}
#pragma thumb reset
