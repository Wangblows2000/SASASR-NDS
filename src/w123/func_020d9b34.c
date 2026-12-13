#include <nitro/types.h>

typedef struct {
    u16 x;
    u16 y;
    u16 touch;
    u16 validity;
} UnkTpEnt_020d9b34;

typedef struct {
    u32 _0;
    void (*cb)(u32 cmd, u32 result, u32 arg);  /* 0x04 */
    UnkTpEnt_020d9b34 cur;                     /* 0x08 */
    u16 idx;                                   /* 0x10 */
    u16 _12;
    UnkTpEnt_020d9b34 *buf;                    /* 0x14 */
    u16 n;                                     /* 0x18 */
    u8 _1a[0x36 - 0x1a];
    u16 state;                                 /* 0x36 */
    u16 err;                                   /* 0x38 */
    u16 busy;                                  /* 0x3a */
} UnkStruct_020d9b34;

typedef union {
    u16 h[2];
    struct {
        u32 x : 12;
        u32 y : 12;
        u32 touch : 1;
        u32 validity : 2;
        u32 : 5;
    } b;
} UnkTpRaw_020d9b34;

extern UnkStruct_020d9b34 data_0212b6a4;
void func_020d86f4(void);

#define TP_RAW ((vu16 *)0x02ffffaa)

static inline void ReadRaw(UnkTpEnt_020d9b34 *e) {
    UnkTpRaw_020d9b34 raw;
    raw.h[0] = TP_RAW[0];
    raw.h[1] = TP_RAW[1];
    e->x = raw.b.x;
    e->y = raw.b.y;
    e->touch = (u8)raw.b.touch;
    e->validity = (u8)raw.b.validity;
}

#pragma thumb on
void func_020d9b34(u32 tag, u32 data, BOOL err) {
    u16 d = data;
    u16 cmd = (d & 0x7f00) >> 8;
    UnkStruct_020d9b34 *st = &data_0212b6a4;
    u32 res;

    if (err) {
        st->err |= (u16)(1 << cmd);
        if (st->cb != NULL) {
            st->cb(cmd, 4, 0);
        }
        return;
    }
    if (cmd == 0x10) {
        if (++st->idx >= st->n) {
            st->idx = 0;
        }
        ReadRaw(&st->buf[st->idx]);
        if (st->cb != NULL) {
            st->cb(cmd, 0, (u8)st->idx);
        }
        return;
    }
    if (!(data & 0x1000000)) {
        return;
    }
    switch ((u8)d) {
    case 0:
        switch (cmd) {
        case 0:
            ReadRaw(&data_0212b6a4.cur);
            st->state = 0;
            break;
        case 1:
            st->state = 2;
            break;
        case 2:
            st->state = 0;
            break;
        }
        st->busy &= (u16)~(1 << cmd);
        if (st->cb != NULL) {
            st->cb(cmd, 0, 0);
        }
        return;
    case 4:
        res = 3;
        goto fail;
    case 2:
        res = 1;
        goto fail;
    case 3:
        res = 2;
    fail:
        st->err |= (u16)(1 << cmd);
        st->busy &= (u16)~(1 << cmd);
        if (st->cb != NULL) {
            st->cb(cmd, (u8)res, 0);
        }
        return;
    default:
        func_020d86f4();
        return;
    }
}
#pragma thumb reset
