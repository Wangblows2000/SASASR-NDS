#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 data[0x578];
    s32 len;            /* 0x578 */
} Buf_020b123c;

typedef struct {
    u8 keys[0x100];
    s32 count;
} Keys_020b123c;

typedef void (*KeyCb_020b123c)(s32 key, Buf_020b123c *buf, void *ud);
typedef void (*IdxCb_020b123c)(s32 key, s32 idx, Buf_020b123c *buf, void *ud);
typedef void (*ListCb_020b123c)(s32 type, Keys_020b123c *keys, void *ud);
typedef s32 (*CountCb_020b123c)(s32 type, void *ud);

typedef struct {
    u8 pad0[0x88];
    KeyCb_020b123c serverKey;       /* 0x88 */
    IdxCb_020b123c playerKey;       /* 0x8c */
    IdxCb_020b123c teamKey;         /* 0x90 */
    ListCb_020b123c keyList;        /* 0x94 */
    CountCb_020b123c count;         /* 0x98 */
    u8 pad9c[0x10c - 0x9c];
    void *ud;                       /* 0x10c */
} Obj_020b123c;

typedef struct {
    s32 type;           /* 0x00 */
    s32 packet;         /* 0x04 */
    s32 key;            /* 0x08 */
    s32 count;          /* 0x0c */
    s32 item;           /* 0x10 */
    Keys_020b123c kl;   /* 0x14 */
} State_020b123c;

extern char data_02112bd0[];
extern char *qr2_registered_key_list[];

BOOL qr2_buffer_addA(Buf_020b123c *buf, const char *s);

BOOL qr_build_split_query_reply(Obj_020b123c *o, Buf_020b123c *buf, State_020b123c *st) {
    s32 k;
    s32 pos;

    if (st->type >= 3)
        return FALSE;
    if (0x578 - buf->len < 0x20)
        return FALSE;
    qr2_buffer_addA(buf, data_02112bd0);
    pos = buf->len++;
    buf->data[pos] = st->packet++;
    while (st->type < 3) {
        if (st->kl.count == 0)
            o->keyList(((volatile State_020b123c *)st)->type, &st->kl, o->ud);
        if (st->count == 0 && st->type != 0)
            st->count = o->count(st->type, o->ud);
        if (0x578 - buf->len < 0x64)
            return TRUE;
        buf->data[buf->len++] = st->type;
        for (; st->key < st->kl.count; st->key++, st->item = 0) {
            k = st->kl.keys[st->key];
            if (!qr2_buffer_addA(buf, qr2_registered_key_list[k]))
                return TRUE;
            if (st->type == 0) {
                o->serverKey(k, buf, o->ud);
                if (0x578 - buf->len < 1)
                    return TRUE;
            } else {
                if (0x578 - buf->len < 1)
                    return TRUE;
                buf->data[buf->len++] = st->item;
                for (; st->item < st->count; st->item++) {
                    if (st->type == 1)
                        o->playerKey(k, st->item, buf, o->ud);
                    else if (st->type == 2)
                        o->teamKey(k, st->item, buf, o->ud);
                    if (0x578 - buf->len < 1)
                        return TRUE;
                }
                if (0x578 - buf->len > 0)
                    buf->data[buf->len++] = 0;
            }
        }
        if (0x578 - buf->len > 0)
            buf->data[buf->len++] = 0;
        st->type++;
        st->key = 0;
        st->count = 0;
        st->item = 0;
        st->kl.count = 0;
    }
    buf->data[pos] |= 0x80;
    return TRUE;
}

#pragma thumb reset
