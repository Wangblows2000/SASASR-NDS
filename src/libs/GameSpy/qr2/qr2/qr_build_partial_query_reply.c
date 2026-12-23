#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 data[0x578];
    s32 len;            /* 0x578 */
} Buf_020b1064;

typedef struct {
    u8 keys[0x100];
    s32 count;
} Keys_020b1064;

typedef void (*KeyCb_020b1064)(s32 key, Buf_020b1064 *buf, void *ud);
typedef void (*IdxCb_020b1064)(s32 key, s32 idx, Buf_020b1064 *buf, void *ud);
typedef void (*ListCb_020b1064)(s32 type, Keys_020b1064 *keys, void *ud);
typedef s32 (*CountCb_020b1064)(s32 type, void *ud);

typedef struct {
    u8 pad0[0x88];
    KeyCb_020b1064 serverKey;       /* 0x88 */
    IdxCb_020b1064 playerKey;       /* 0x8c */
    IdxCb_020b1064 teamKey;         /* 0x90 */
    ListCb_020b1064 keyList;        /* 0x94 */
    CountCb_020b1064 count;         /* 0x98 */
    u8 pad9c[0x10c - 0x9c];
    void *ud;                       /* 0x10c */
} Obj_020b1064;

#define SWAP16(x) ((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00))

extern char *qr2_registered_key_list[];
extern char data_02112bc4[];
extern char data_02112bcc[];

void qr2_buffer_addA(Buf_020b1064 *buf, const char *s);

void qr_build_partial_query_reply(Obj_020b1064 *o, Buf_020b1064 *buf, s32 type, s32 nkeys, u8 *keys) {
    Keys_020b1064 kl;
    u16 tmp;
    s32 n;
    s32 j;
    s32 saved;
    s32 i;
    char *s;

    kl.count = 0;
    if (nkeys == 0)
        return;
    if (type == 1 || type == 2) {
        if ((u32)(0x578 - buf->len) < 2)
            return;
        n = o->count(type, o->ud);
        tmp = SWAP16((u16)n);
        {
            u8 *dst;
            u8 *src;
            dst = &buf->data[buf->len];
            src = (u8 *)&tmp;
            dst[0] = src[0];
            dst[1] = src[1];
        }
        buf->len += 2;
    } else {
        n = 1;
    }
    if (nkeys == 0xff) {
        o->keyList(type, &kl, o->ud);
        for (i = 0; i < kl.count; i++) {
            s = qr2_registered_key_list[kl.keys[i]];
            if (s == NULL)
                s = data_02112bc4;
            qr2_buffer_addA(buf, s);
            if (type == 0) {
                saved = buf->len;
                o->serverKey(kl.keys[i], buf, o->ud);
                if (saved == buf->len)
                    qr2_buffer_addA(buf, data_02112bcc);
            }
        }
        if (0x578 - buf->len < 1)
            return;
        buf->data[buf->len++] = 0;
        nkeys = kl.count;
        keys = kl.keys;
        if (type == 0)
            return;
    }
    for (j = 0; j < n; j++) {
        for (i = 0; i < nkeys; i++) {
            saved = buf->len;
            if (type == 0)
                o->serverKey(keys[i], buf, o->ud);
            else if (type == 1)
                o->playerKey(keys[i], j, buf, o->ud);
            else if (type == 2)
                o->teamKey(keys[i], j, buf, o->ud);
            if (saved == buf->len)
                qr2_buffer_addA(buf, data_02112bcc);
        }
    }
}

#pragma thumb reset
