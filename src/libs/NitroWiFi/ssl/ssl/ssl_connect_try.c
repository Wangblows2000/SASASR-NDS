#include <nitro/types.h>

typedef struct {
    u8 pad0[0x30];
    u8 f30;
    u8 f31;
} UnkSsl_020be7b8;

typedef struct {
    u8 pad0[0xc];
    UnkSsl_020be7b8 *ssl;
    u8 pad10[0x8];
    u16 f18;
    u8 pad1a[2];
    void *f1c;
} UnkConn_020be7b8;

void send_client_hello(UnkConn_020be7b8 *c);
s32 parse_record(UnkConn_020be7b8 *c);
void create_key_block(UnkSsl_020be7b8 *s);
s32 mustget_change_cipher_spec_and_finished(UnkConn_020be7b8 *c);
void send_change_cipher_spec_and_finished(UnkConn_020be7b8 *c);
void send_client_key_exchange(UnkConn_020be7b8 *c);
void create_master_secret(UnkSsl_020be7b8 *s);
void cache_session(UnkSsl_020be7b8 *s, void *p, u16 n);

#pragma thumb on
s32 ssl_connect_try(UnkConn_020be7b8 *c) {
    UnkSsl_020be7b8 *s = c->ssl;
    s32 r;
    send_client_hello(c);
    for (;;) {
        r = parse_record(c);
        if (r == 9)
            return 1;
        if (r == 4 || s->f31 != 0)
            break;
    }
    if (s->f31 != 0) {
        create_key_block(s);
        if (mustget_change_cipher_spec_and_finished(c) != 0)
            return 1;
        send_change_cipher_spec_and_finished(c);
    } else {
        send_client_key_exchange(c);
        create_master_secret(s);
        if (s->f30 != 0)
            cache_session(s, c->f1c, c->f18);
        create_key_block(s);
        send_change_cipher_spec_and_finished(c);
        if (mustget_change_cipher_spec_and_finished(c) != 0)
            return 1;
    }
    ((u8 *)s)[0x455] = 8;
    return 0;
}
#pragma thumb reset
