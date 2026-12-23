#include <nitro/types.h>

typedef struct {
    u8 master[0x30];
    u16 f30;
    u16 cipher;
    u8 crand[0x20];
    u8 srand[0x20];
    u8 keys[0x48];
    u8 *wmac;
    u8 *wkey;
    u8 padc4[4];
    u8 wrc4[0x1d4 - 0xc8];
    u8 *rmac;
    u8 *rkey;
    u8 pad1dc[4];
    u8 rrc4[0x348 - 0x1e0];
    u8 sha[0x3fc - 0x348];
    u8 md5[0x454 - 0x3fc];
    u8 side;
} UnkSsl_020bd7e4;

void CPSi_sha1_init(void *h);
void CPSi_sha1_calc(void *h, const void *data, u32 n);
void CPSi_sha1_result(void *h, void *out);
void CPSi_md5_init(void *h);
void CPSi_md5_calc(void *h, const void *data, u32 n);
void CPSi_md5_result(void *h, void *out);
void CPSi_rc4_init(void *rc4, const void *key, u32 n);

#pragma thumb on
void create_key_block(UnkSsl_020bd7e4 *c) {
    u8 buf[0x18];
    int i;
    int maclen;
    int keylen;
    int total;
    int ivlen;
    int j;
    int n;
    u8 *sha;
    switch (c->cipher) {
    case 4:
        maclen = 0x10;
        keylen = 0x10;
        ivlen = 0;
        break;
    case 5:
        maclen = 0x14;
        keylen = 0x10;
        ivlen = 0;
        break;
    }
    total = (maclen + keylen + ivlen) * 2;
    i = 0;
    if (i * 16 < total) {
        do {
            sha = c->sha;
            CPSi_sha1_init(sha);
            buf[0] = 'A' + i;
            n = i + 1;
            for (j = 0; j < n; j++)
                CPSi_sha1_calc(sha, buf, 1);
            CPSi_sha1_calc(sha, c->master, 0x30);
            CPSi_sha1_calc(sha, c->srand, 0x20);
            CPSi_sha1_calc(sha, c->crand, 0x20);
            CPSi_sha1_result(sha, buf + 1);
            sha = c->md5;
            CPSi_md5_init(sha);
            CPSi_md5_calc(sha, c->master, 0x30);
            CPSi_md5_calc(sha, buf + 1, 0x14);
            CPSi_md5_result(sha, c->keys + i * 16);
        } while (++i * 16 < total);
    }
    if (c->side) {
        c->rmac = c->keys;
        c->rkey = c->keys + maclen * 2;
        c->wmac = c->keys + maclen;
        c->wkey = c->wmac + maclen + keylen;
    } else {
        c->wmac = c->keys;
        c->wkey = c->keys + maclen * 2;
        c->rmac = c->keys + maclen;
        c->rkey = c->rmac + maclen + keylen;
    }
    CPSi_rc4_init(c->rrc4, c->rkey, 0x10);
    CPSi_rc4_init(c->wrc4, c->wkey, 0x10);
}
#pragma thumb reset
