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

void func_020bf01c(void *ctx);
void func_020bf04c(void *ctx, const void *p, u32 n);
void func_020bf0cc(void *ctx, u8 *out);
void func_020bf6c8(void *ctx);
void func_020bf700(void *ctx, const void *p, u32 n);
void func_020bf780(void *ctx, u8 *out);
void func_020d5174(void *dst, s32 v, u32 n);
void func_020bf834(void *ctx, u8 *p, s32 n);
void func_020bdb50(u8 *seq);

s32 func_020bdd04(UnkStruct_020bdd04 *s, u8 *rec) {
    u8 pad[0x30];
    s32 len;
    u8 *p;

    len = (rec[3] << 8) + rec[4];
    p = rec + 5;
    switch (s->cipher) {
    case 4:
        func_020bf01c(s->md5);
        func_020bf04c(s->md5, s->macsecret, 0x10);
        func_020d5174(pad, 0x36, 0x30);
        func_020bf04c(s->md5, pad, 0x30);
        func_020bf04c(s->md5, s->seq, 8);
        func_020bf04c(s->md5, rec, 1);
        func_020bf04c(s->md5, rec + 3, len + 2);
        func_020bf0cc(s->md5, p + len);
        func_020bf01c(s->md5);
        func_020bf04c(s->md5, s->macsecret, 0x10);
        func_020d5174(pad, 0x5c, 0x30);
        func_020bf04c(s->md5, pad, 0x30);
        func_020bf04c(s->md5, p + len, 0x10);
        func_020bf0cc(s->md5, p + len);
        len += 0x10;
        break;
    case 5:
        func_020bf6c8(s->sha);
        func_020bf700(s->sha, s->macsecret, 0x14);
        func_020d5174(pad, 0x36, 0x28);
        func_020bf700(s->sha, pad, 0x28);
        func_020bf700(s->sha, s->seq, 8);
        func_020bf700(s->sha, rec, 1);
        func_020bf700(s->sha, rec + 3, len + 2);
        func_020bf780(s->sha, p + len);
        func_020bf6c8(s->sha);
        func_020bf700(s->sha, s->macsecret, 0x14);
        func_020d5174(pad, 0x5c, 0x28);
        func_020bf700(s->sha, pad, 0x28);
        func_020bf700(s->sha, p + len, 0x14);
        func_020bf780(s->sha, p + len);
        len += 0x14;
        break;
    }
    rec[3] = len >> 8;
    rec[4] = len;
    func_020bf834(s->rc4, rec + 5, len);
    func_020bdb50(s->seq2);
    return len + 5;
}

#pragma thumb reset
