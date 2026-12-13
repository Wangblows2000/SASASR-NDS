#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u16 unkC;
    u16 unkE;
    u8 pad10[6];
    u8 unk16;
    u8 unk17;
    u8 pad18[0xc];
    u32 unk24;
} UnkEnt_020975d8;

u8 *func_020996c0(void);
s32 func_02099778(void);
UnkEnt_020975d8 *func_020999a4(s32);
u32 *func_0209998c(void);
BOOL func_02096874(u32);
void func_0209777c(void);
void func_02097410(s32, u8);
void func_020977dc(void);
void func_02096960(s32);
u64 func_020d7dd8(void);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F16(o) (*(u16 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))
#define F64(o) (*(u64 *)(func_020996c0() + (o)))

static inline UnkEnt_020975d8 *Self(void) {
    return (UnkEnt_020975d8 *)(func_020996c0() + 0x554);
}

BOOL func_020975d8(void) {
    u64 elapsed;
    u64 now;
    s32 i;
    u8 id;

    if (F32(0x61c) == 8 || F32(0x61c) == 0x13 || F32(0x61c) == 0x17 || F32(0x61c) == 0x14) {
        now = func_020d7dd8();
        elapsed = ((now - F64(0x658)) * 64) / 0x82ea;
    } else {
        return TRUE;
    }
    switch ((s32)F32(0x61c)) {
    case 8:
        if (F64(0x670) < elapsed) {
            func_02099778();
            F32(0x57c) = 0;
            if (func_02096874(*func_0209998c()) == 0) {
                return FALSE;
            }
        }
        break;
    case 0x13:
        if (6000 < elapsed) {
            F8(0x62c)++;
            if (F8(0x62c) > 5) {
                F8(0x62c) = 0;
                now = func_020d7dd8();
                F64(0x658) = now;
                func_0209777c();
            } else {
                for (i = 1; i < func_02099778(); i++) {
                    id = func_020999a4(i)->unk16;
                    if (!(F32(0x650) & (1 << id))) {
                        func_02097410(id, 2);
                    }
                }
                id = Self()->unk16;
                if (!(F32(0x650) & (1 << id))) {
                    func_02097410(id, 2);
                }
            }
        }
        break;
    case 0x17:
        if (3000 < elapsed) {
            func_020977dc();
        }
        break;
    case 0x14:
        if (F16(0x630) < elapsed) {
            func_02096960(3);
        }
        break;
    }
    return TRUE;
}

#pragma thumb reset
