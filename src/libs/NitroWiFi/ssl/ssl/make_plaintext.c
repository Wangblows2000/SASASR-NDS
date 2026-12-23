#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x32];
    u16 cipher;                 /* 0x032 */
    u8 pad34[0x1d4 - 0x34];
    u8 *macsecret;              /* 0x1d4 */
    u8 pad1d8[0x2e4 - 0x1d8];
    u8 seq[8];                  /* 0x2e4 */
    u8 seq2[8];                 /* 0x2ec */
    u8 pad2f4[0x348 - 0x2f4];
    u8 sha[0x3fc - 0x348];      /* 0x348 */
    u8 md5[0x455 - 0x3fc];      /* 0x3fc */
    u8 state;                   /* 0x455 */
} UnkStruct_020bdb7c;

s32 decrypt(UnkStruct_020bdb7c *s, u8 *p, s32 n);
void CPSi_md5_init(void *ctx);
void CPSi_md5_calc(void *ctx, const void *p, u32 n);
void CPSi_md5_result(void *ctx, u8 *out);
void CPSi_sha1_init(void *ctx);
void CPSi_sha1_calc(void *ctx, const void *p, u32 n);
void CPSi_sha1_result(void *ctx, u8 *out);
void MI_CpuFill8(void *dst, s32 v, u32 n);
s32 memcmp(const void *a, const void *b, u32 n);
void add1_be8(u8 *seq);

s32 make_plaintext(UnkStruct_020bdb7c *s, u8 *rec) {
    u8 mac[0x14];
    u8 pad[0x30];
    u32 maclen;
    s32 len;

    len = decrypt(s, rec + 5, (rec[3] << 8) + rec[4]);
    switch (s->cipher) {
    case 4:
        len -= 0x10;
        rec[3] = len >> 8;
        rec[4] = len;
        maclen = 0x10;
        CPSi_md5_init(s->md5);
        CPSi_md5_calc(s->md5, s->macsecret, maclen);
        MI_CpuFill8(pad, 0x36, 0x30);
        CPSi_md5_calc(s->md5, pad, 0x30);
        CPSi_md5_calc(s->md5, s->seq, 8);
        CPSi_md5_calc(s->md5, rec, 1);
        CPSi_md5_calc(s->md5, rec + 3, len + 2);
        CPSi_md5_result(s->md5, mac);
        maclen = 0x10;
        CPSi_md5_init(s->md5);
        CPSi_md5_calc(s->md5, s->macsecret, 0x10);
        MI_CpuFill8(pad, 0x5c, 0x30);
        CPSi_md5_calc(s->md5, pad, 0x30);
        CPSi_md5_calc(s->md5, mac, 0x10);
        CPSi_md5_result(s->md5, mac);
        break;
    case 5:
        len -= 0x14;
        rec[3] = len >> 8;
        rec[4] = len;
        maclen = 0x14;
        CPSi_sha1_init(s->sha);
        CPSi_sha1_calc(s->sha, s->macsecret, maclen);
        MI_CpuFill8(pad, 0x36, 0x28);
        CPSi_sha1_calc(s->sha, pad, 0x28);
        CPSi_sha1_calc(s->sha, s->seq, 8);
        CPSi_sha1_calc(s->sha, rec, 1);
        CPSi_sha1_calc(s->sha, rec + 3, len + 2);
        CPSi_sha1_result(s->sha, mac);
        maclen = 0x14;
        CPSi_sha1_init(s->sha);
        CPSi_sha1_calc(s->sha, s->macsecret, 0x14);
        MI_CpuFill8(pad, 0x5c, 0x28);
        CPSi_sha1_calc(s->sha, pad, 0x28);
        CPSi_sha1_calc(s->sha, mac, 0x14);
        CPSi_sha1_result(s->sha, mac);
        break;
    }
    if (memcmp(rec + 5 + len, mac, maclen) != 0) s->state = 9;
    add1_be8(s->seq2);
    return len + 5;
}

#pragma thumb reset
