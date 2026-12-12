#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 pad8[4];
    u16 unkC;
} UnkEnt_0209918c;

u8 *func_020996c0(void);
UnkEnt_0209918c *func_020999a4(s32);
UnkEnt_0209918c *func_02099a00(u32);
void func_02094480(s32);
BOOL func_02099660(void);
s32 func_02091814(void);
BOOL func_02092588(void);
s32 func_02099778(void);
s32 func_02094eb8(s32, u32, u32, u16, void *, u32);
BOOL func_02096258(void);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))

BOOL func_0209918c(u32 a0, u32 a1, u32 a2) {
    u32 buf[4];
    s32 n = 0;
    UnkEnt_0209918c *self = func_020999a4(0);
    u32 mask = F32(0x1c);
    UnkEnt_0209918c *e;
    BOOL flag;
    BOOL r;
    s32 i;
    if (a1 != 0) {
        F32(0x1c) |= 1 << a0;
    } else {
        F32(0x1c) &= ~(1 << a0);
    }
    if (mask != F32(0x1c)) {
        func_02094480(-1);
    }
    mask = F32(0x1c);
    if (!func_02099660()) {
        mask &= ~(1 << func_02091814());
    }
    r = func_02092588();
    flag = TRUE;
    if (!(a1 != 0 && r) && (a1 != 0 || r)) {
        flag = FALSE;
    }
    if (a2 == 1) {
        e = func_02099a00(a0);
        buf[0] = F32(0x678);
        buf[1] = 1;
        n += 2;
        if (flag && F8(0x30) != 0) {
            buf[n++] = a1;
            buf[n++] = mask;
        }
        func_02094eb8(0x82, e->unk0, e->unk4, e->unkC, buf, n);
        if (func_02096258()) {
            return FALSE;
        }
    }
    if (flag && F8(0x30) != 1) {
        F8(0x30) = 1;
        buf[0] = F32(0x678);
        buf[1] = 1;
        buf[2] = a1;
        buf[3] = mask;
        for (i = 0; i < func_02099778(); i++) {
            UnkEnt_0209918c *e = func_020999a4(i);
            if (e != self) {
                func_02094eb8(0x82, e->unk0, e->unk4, e->unkC, buf, 4);
                if (func_02096258()) {
                    return FALSE;
                }
            }
        }
    }
    return TRUE;
}

#pragma thumb reset
