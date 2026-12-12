#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x40];
    s32 f40;
    s32 f44;
} UnkSub_020ade6c;

typedef struct {
    u8 pad0[8];
    UnkSub_020ade6c *f8;
    u8 pad0c[0x5a];
    u16 f66;
} UnkStruct_020ade6c;

BOOL func_020ad804(UnkStruct_020ade6c *o);
u16 func_020ad77c(u8 *p, s32 off);
BOOL func_020ad82c(UnkStruct_020ade6c *o, s32 ack);
void func_020ade4c(UnkStruct_020ade6c *o);
BOOL func_020adbec(UnkStruct_020ade6c *o, s32 type, u8 *data, s32 len);
BOOL func_020addfc(UnkStruct_020ade6c *o);
s32 func_020ad7a0(s32 a, s32 b);
BOOL func_020adc90(UnkStruct_020ade6c *o, s32 type, s32 seq, u8 *data, s32 len, BOOL *out);
BOOL func_020ad810(UnkStruct_020ade6c *o);

BOOL func_020ade6c(UnkStruct_020ade6c *o, s32 type, u8 *buf, s32 len) {
    s32 hdr;
    s32 seq;
    s32 ack;
    s32 d;
    BOOL flag;

    hdr = o->f8->f44 + 7;
    if (len < hdr) {
        if (func_020ad804(o)) {
            return TRUE;
        }
        return FALSE;
    }
    seq = func_020ad77c(buf + o->f8->f44, 3);
    ack = func_020ad77c(buf + o->f8->f44, 5);
    if (o->f8->f40 == 2 && type == 0) {
        buf[(u32)(o->f8->f44 + 5)] = buf[0];
        buf[(u32)(o->f8->f44 + 6)] = buf[1];
        d = hdr - o->f8->f44;
        buf += d;
        len -= d;
    } else {
        buf += hdr;
        len -= hdr;
    }
    if (!func_020ad82c(o, ack)) {
        return FALSE;
    }
    if (seq == o->f66) {
        func_020ade4c(o);
        if (!func_020adbec(o, type, buf, len)) {
            return FALSE;
        }
        if (func_020addfc(o)) {
            return TRUE;
        }
        return FALSE;
    }
    if (func_020ad7a0(seq, o->f66) < 0) {
        func_020ade4c(o);
        return TRUE;
    }
    if (!func_020adc90(o, type, seq, buf, len, &flag)) {
        return FALSE;
    }
    if (flag && !func_020ad810(o)) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
