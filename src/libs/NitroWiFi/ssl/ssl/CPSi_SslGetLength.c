#include <nitro/types.h>

typedef struct {
    u8 pad0[0x455];
    u8 state;
    u8 f456;
    u8 pad457[0x824 - 0x457];
    u8 *buf;
    s32 len;
    s32 pos;
} UnkSsl_020bea4c;

typedef struct {
    u8 pad0[0x8];
    u8 f8;
    u8 pad9[3];
    UnkSsl_020bea4c *ssl;
} UnkConn_020bea4c;

void try_fill_record(UnkConn_020bea4c *c);

#pragma thumb on
s32 CPSi_SslGetLength(UnkConn_020bea4c *c) {
    UnkSsl_020bea4c *s = c->ssl;
    if (s->buf == NULL || s->f456 == 0)
        try_fill_record(c);
    if (s->buf != NULL && s->f456 != 0)
        return s->len - s->pos;
    if (s->buf == NULL) {
        if (c->f8 != 4 || s->state == 9)
            return -1;
    }
    return 0;
}
#pragma thumb reset
