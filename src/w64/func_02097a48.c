#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u8 pad4[0x12];
    u8 unk16;
} UnkEnt_02097a48;

u8 *func_020996c0(void);
u64 func_020d7dd8(void);
u64 func_020e7ef4(u64, u64);
UnkEnt_02097a48 *func_020999a4(s32);
BOOL func_0209782c(u32, u32);
BOOL func_020972d4(u32);
s32 func_02099778(void);
void func_02097090(u32);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))

BOOL func_02097a48(void) {
    u64 ms;
    s32 i;
    if (F32(0x61c) == 7 || F32(0x61c) == 0x11 || F32(0x61c) == 0x12) {
        u64 now = func_020d7dd8();
        ms = func_020e7ef4((now - *(u64 *)(func_020996c0() + 0x660)) << 6, 0x82ea);
    } else {
        return TRUE;
    }
    switch (F32(0x61c)) {
    case 7:
        if (ms > 6000) {
            if (!func_0209782c(func_020999a4(0)->unk0, 0xe)) {
                return FALSE;
            }
        }
        break;
    case 0x11:
        if (ms > 6000) {
            F8(0x62d)++;
            if (F8(0x62d) > 5) {
                if (!func_020972d4(F32(0x654))) {
                    return FALSE;
                }
                if (func_02099778() > 1) {
                    u64 v;
                    u8 *p;
                    F8(0x62d) = 0;
                    v = func_020d7dd8();
                    p = func_020996c0();
                    *(u32 *)(p + 0x660) = (u32)v;
                    *(u32 *)(p + 0x664) = (u32)(v >> 32);
                } else {
                    func_02097090(2);
                }
            } else {
                for (i = 1; i < func_02099778(); i++) {
                    UnkEnt_02097a48 *e = func_020999a4(i);
                    if (!(F32(0x654) & (1 << e->unk16))) {
                        if (!func_0209782c(e->unk0, 0xd)) {
                            return FALSE;
                        }
                    }
                }
            }
        }
        break;
    case 0x12:
        if (ms > *(u16 *)(func_020996c0() + 0x632)) {
            func_02097090(2);
        }
        break;
    }
    return TRUE;
}

#pragma thumb reset
