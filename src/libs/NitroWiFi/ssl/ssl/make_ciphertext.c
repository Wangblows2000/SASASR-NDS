#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x32];
    u16 cipher;                 /* 0x032 */
    u8 pad34[0xbc - 0x34];
    u8 *macsecret;              /* 0x0bc */
    u8 padc0[8];
    u8 rc4[0x1cc - 0xc8];       /* 0x0c8 */
    u8 seq[8];                  /* 0x1cc */
    u8 seq2[8];                 /* 0x1d4 */
    u8 pad1dc[0x348 - 0x1dc];
    u8 sha[0x3fc - 0x348];      /* 0x348 */
    u8 md5[0x455 - 0x3fc];      /* 0x3fc */
} UnkStruct_020bdd04;

void CPSi_md5_init(void *ctx);
void CPSi_md5_calc(void *ctx, const void *p, u32 n);
void CPSi_md5_result(void *ctx, u8 *out);
void CPSi_sha1_init(void *ctx);
void CPSi_sha1_calc(void *ctx, const void *p, u32 n);
void CPSi_sha1_result(void *ctx, u8 *out);
void MI_CpuFill8(void *dst, s32 v, u32 n);
void CPSi_rc4_crypt(void *ctx, u8 *p, s32 n);
void add1_be8(u8 *seq);

s32 make_ciphertext(UnkStruct_020bdd04 *s, u8 *rec) {
    u8 pad[0x30];
    s32 len;
    u8 *p;

    len = (rec[3] << 8) + rec[4];
    p = rec + 5;
    switch (s->cipher) {
    case 4:
        CPSi_md5_init(s->md5);
        CPSi_md5_calc(s->md5, s->macsecret, 0x10);
        MI_CpuFill8(pad, 0x36, 0x30);
        CPSi_md5_calc(s->md5, pad, 0x30);
        CPSi_md5_calc(s->md5, s->seq, 8);
        CPSi_md5_calc(s->md5, rec, 1);
        CPSi_md5_calc(s->md5, rec + 3, len + 2);
        CPSi_md5_result(s->md5, p + len);
        CPSi_md5_init(s->md5);
        CPSi_md5_calc(s->md5, s->macsecret, 0x10);
        MI_CpuFill8(pad, 0x5c, 0x30);
        CPSi_md5_calc(s->md5, pad, 0x30);
        CPSi_md5_calc(s->md5, p + len, 0x10);
        CPSi_md5_result(s->md5, p + len);
        len += 0x10;
        break;
    case 5:
        CPSi_sha1_init(s->sha);
        CPSi_sha1_calc(s->sha, s->macsecret, 0x14);
        MI_CpuFill8(pad, 0x36, 0x28);
        CPSi_sha1_calc(s->sha, pad, 0x28);
        CPSi_sha1_calc(s->sha, s->seq, 8);
        CPSi_sha1_calc(s->sha, rec, 1);
        CPSi_sha1_calc(s->sha, rec + 3, len + 2);
        CPSi_sha1_result(s->sha, p + len);
        CPSi_sha1_init(s->sha);
        CPSi_sha1_calc(s->sha, s->macsecret, 0x14);
        MI_CpuFill8(pad, 0x5c, 0x28);
        CPSi_sha1_calc(s->sha, pad, 0x28);
        CPSi_sha1_calc(s->sha, p + len, 0x14);
        CPSi_sha1_result(s->sha, p + len);
        len += 0x14;
        break;
    }
    rec[3] = len >> 8;
    rec[4] = len;
    CPSi_rc4_crypt(s->rc4, rec + 5, len);
    add1_be8(s->seq2);
    return len + 5;
}

#pragma thumb reset
