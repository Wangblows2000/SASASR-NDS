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

extern void (*CPSiFree)(void *p);

s32 tcp_read_raw_nbytes(u8 *dst, s32 len, UnkConn_020be894 *c);
void parse_record_in_buf(UnkSsl_020be894 *s, u8 *buf);
s32 parse_record(UnkConn_020be894 *c);

#pragma thumb on
u8 *CPSi_SslRead(s32 *outLen, UnkConn_020be894 *c) {
    UnkSsl_020be894 *s = c->ssl;
    if (s->buf != NULL && s->f456 == 0) {
        if (tcp_read_raw_nbytes(s->buf + s->pos, s->len - s->pos, c) != 0) {
            CPSiFree(s->buf);
            s->buf = NULL;
            *outLen = 0;
            return NULL;
        }
        parse_record_in_buf(s, s->buf);
        if (s->f456 == 0)
            s->buf = NULL;
    }
    while (s->buf == NULL) {
        if (parse_record(c) == 9) {
            *outLen = 0;
            return NULL;
        }
    }
    *outLen = s->len - s->pos;
    return s->buf + s->pos;
}
#pragma thumb reset
