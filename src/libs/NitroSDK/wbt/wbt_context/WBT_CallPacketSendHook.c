#include <nitro/types.h>

typedef struct { u8 type; u8 _1[0x23]; } Ent_020dc30c;

typedef struct {
    u8 _0[0x2fc];
    s32 last;     /* 0x2fc */
    u8 _300[0x30c - 0x300];
    s32 mask;     /* 0x30c */
} UnkStruct_020dc30c;

extern u32 kResponseOrder_wbt[];
s32 MATH_CountLeadingZerosFunc(u32 x);
s32 WBTi_MakeResponse(UnkStruct_020dc30c *o, s32 idx, u8 *out, s32 size, u32 type, u32 flag);
s32 WBTi_MakeRequest(UnkStruct_020dc30c *o, u8 *out, s32 size);
s32 WBTi_MakeBlockResponse(UnkStruct_020dc30c *o, u8 *out, s32 size);

static inline void Put16(u8 *p, u16 v) {
    p[0] = v;
    p[1] = v >> 8;
}

#pragma thumb on
s32 WBT_CallPacketSendHook(UnkStruct_020dc30c *o, u8 *out, s32 size, BOOL flag) {
    s32 r = 0;

    if (o->last == -1) {
        o->last = flag ? 1 : 0;
    }
    if (out == NULL || size <= 0) {
        return 0;
    }
    if (o->mask != 0) {
        Ent_020dc30c *base;
        s32 low;
        s32 mask = o->mask;
        s32 j;
        s32 i;

        if (!(mask & (1 << o->last))) {
            o->last = 31 - MATH_CountLeadingZerosFunc(mask);
        }
        i = o->last;
        low = ~mask;
        low &= mask - 1;
        base = (Ent_020dc30c *)((u8 *)o + 0xac);
        do {
            i++;
            if ((1 << i) > mask) {
                i = 32 - MATH_CountLeadingZerosFunc(low);
            }
            if (mask & (1 << i)) {
                Ent_020dc30c *e = &base[i];
                for (j = 0; r == 0 && kResponseOrder_wbt[j] != 0; j++) {
                    if (e->type == kResponseOrder_wbt[j]) {
                        r = WBTi_MakeResponse(o, i, out, size, kResponseOrder_wbt[j], 0);
                    }
                }
                if (r != 0) {
                    o->last = i;
                }
            }
        } while (i != o->last);
    }
    if (r == 0) {
        if (flag) {
            if ((r = WBTi_MakeRequest(o, out, size)) == 0) {
                r = WBTi_MakeBlockResponse(o, out, size);
            }
        } else {
            if ((r = WBTi_MakeBlockResponse(o, out, size)) == 0) {
                r = WBTi_MakeRequest(o, out, size);
            }
        }
        if (r == 0) {
            u32 v = flag ? 0xfffe : 1;
            out[0] = 1;
            Put16(out + 1, (u16)(s32)(u16)v);
            out[3] = 0;
            r = 4;
        }
    }
    return r;
}
#pragma thumb reset
