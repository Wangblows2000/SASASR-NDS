#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
} UnkEnt_02097898;

u8 *func_020996c0(void);
s32 func_020918f8(void);
void func_020996cc(u32);
void func_02099ac8(void);
BOOL func_0209782c(u32, u32);
s32 func_02099778(void);
UnkEnt_02097898 *func_020999a4(s32);
u32 func_02097cd4(u32, u32);
u32 func_02097ce8(u32);
void func_02097090(u32);
u64 func_020d7dd8(void);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F16(o) (*(u16 *)(func_020996c0() + (o)))
#define F64(o) (*(u64 *)(func_020996c0() + (o)))

BOOL func_02097898(u32 a, s32 b, u32 c) {
    u64 now;
    u64 v;
    u32 k;
    s32 i;

    if (func_020918f8() != 5) {
        return TRUE;
    }
    switch (b) {
    case 0xd:
        if (F32(0x61c) != 7) {
            func_020996cc(7);
            F32(0x680) = c;
            if (F32(0x57c) != 0) {
                F32(0x57c) = 0;
            }
            func_02099ac8();
        }
        if (!func_0209782c(a, 0xe)) {
            return FALSE;
        }
        break;
    case 0xe:
        if (F32(0x61c) == 0x11) {
            now = func_020d7dd8();
            if (((now - F64(0x660)) * 64 / 0x82ea) / 2 > 300) {
                v = ((now - F64(0x660)) * 64 / 0x82ea) / 2 - 300;
                if (F16(0x632) < v) {
                    F16(0x632) = v;
                }
            }
            k = func_02097cd4(a, 0);
            if (k != 0xff) {
                F32(0x654) |= 1 << k;
            }
            if (func_02097ce8(1) == F32(0x654)) {
                for (i = 1; i < func_02099778(); i++) {
                    if (!func_0209782c(func_020999a4(i)->unk0, 0xf)) {
                        return FALSE;
                    }
                }
                func_020996cc(0x12);
            }
        } else {
            if (!func_0209782c(a, 0xf)) {
                return FALSE;
            }
        }
        break;
    case 0xf:
        if (F32(0x61c) == 7) {
            func_02097090(2);
        }
        break;
    }
    return TRUE;
}

#pragma thumb reset
