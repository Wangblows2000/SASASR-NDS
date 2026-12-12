#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 pad8[4];
    u16 unkC;
} UnkEnt_02096180;

u8 *func_020996c0(void);
void func_020b0b84(u32);
u8 func_02099a40(void);
s32 *func_02099978(void);
s32 func_02099778(void);
UnkEnt_02096180 *func_020999a4(s32);
s32 func_02094eb8(s32, u32, u32, u16, void *, u32);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))

s32 func_02096180(u32 a0) {
    u32 buf[16];
    s32 *me;
    s32 i;
    s32 r;
    if (F8(0x18) != 0 && a0 == F32(0x5dc)) {
        return 0;
    }
    F8(0x18) = 1;
    F32(0x5dc) = a0;
    F32(0x638) = 0;
    F32(0x644) = 0;
    func_020b0b84(F32(0x10));
    F32(0x67c) = 0;
    r = func_02099a40();
    F8(0x56a) = r;
    if (F32(0x5a4) == 0) {
        buf[0] = F32(0x554);
        buf[1] = F8(0x56a);
        me = func_02099978();
        for (i = 0; i < func_02099778(); i++) {
            UnkEnt_02096180 *e = func_020999a4(i);
            if (*me != e->unk0) {
                r = func_02094eb8(7, e->unk0, e->unk4, e->unkC, buf, 2);
                if (r != 0) {
                    return r;
                }
            }
        }
    }
    return 0;
}

#pragma thumb reset
