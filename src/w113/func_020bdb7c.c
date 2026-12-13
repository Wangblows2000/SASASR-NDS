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

s32 func_020bdb68(UnkStruct_020bdb7c *s, u8 *p, s32 n);
void func_020bf01c(void *ctx);
void func_020bf04c(void *ctx, const void *p, u32 n);
void func_020bf0cc(void *ctx, u8 *out);
void func_020bf6c8(void *ctx);
void func_020bf700(void *ctx, const void *p, u32 n);
void func_020bf780(void *ctx, u8 *out);
void func_020d5174(void *dst, s32 v, u32 n);
s32 func_020e1324(const void *a, const void *b, u32 n);
void func_020bdb50(u8 *seq);

s32 func_020bdb7c(UnkStruct_020bdb7c *s, u8 *rec) {
    u8 mac[0x14];
    u8 pad[0x30];
    u32 maclen;
    s32 len;

    len = func_020bdb68(s, rec + 5, (rec[3] << 8) + rec[4]);
    switch (s->cipher) {
    case 4:
        len -= 0x10;
        rec[3] = len >> 8;
        rec[4] = len;
        maclen = 0x10;
        func_020bf01c(s->md5);
        func_020bf04c(s->md5, s->macsecret, maclen);
        func_020d5174(pad, 0x36, 0x30);
        func_020bf04c(s->md5, pad, 0x30);
        func_020bf04c(s->md5, s->seq, 8);
        func_020bf04c(s->md5, rec, 1);
        func_020bf04c(s->md5, rec + 3, len + 2);
        func_020bf0cc(s->md5, mac);
        maclen = 0x10;
        func_020bf01c(s->md5);
        func_020bf04c(s->md5, s->macsecret, 0x10);
        func_020d5174(pad, 0x5c, 0x30);
        func_020bf04c(s->md5, pad, 0x30);
        func_020bf04c(s->md5, mac, 0x10);
        func_020bf0cc(s->md5, mac);
        break;
    case 5:
        len -= 0x14;
        rec[3] = len >> 8;
        rec[4] = len;
        maclen = 0x14;
        func_020bf6c8(s->sha);
        func_020bf700(s->sha, s->macsecret, maclen);
        func_020d5174(pad, 0x36, 0x28);
        func_020bf700(s->sha, pad, 0x28);
        func_020bf700(s->sha, s->seq, 8);
        func_020bf700(s->sha, rec, 1);
        func_020bf700(s->sha, rec + 3, len + 2);
        func_020bf780(s->sha, mac);
        maclen = 0x14;
        func_020bf6c8(s->sha);
        func_020bf700(s->sha, s->macsecret, 0x14);
        func_020d5174(pad, 0x5c, 0x28);
        func_020bf700(s->sha, pad, 0x28);
        func_020bf700(s->sha, mac, 0x14);
        func_020bf780(s->sha, mac);
        break;
    }
    if (func_020e1324(rec + 5 + len, mac, maclen) != 0) s->state = 9;
    func_020bdb50(s->seq2);
    return len + 5;
}

#pragma thumb reset
