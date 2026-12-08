#include <nitro/types.h>
#include <w31/ctx454.h>

#pragma thumb on

BOOL func_02075744(void);
void func_020d5040(u32, void *, u32);
u32 func_0208f72c(const u16 *);
void func_020d5058(const void *, void *, u32);
s32 func_0206f5d4(void);
void func_020909c0(s32, s32);
void func_02091b08(s32);
void func_0209c728(u32);

BOOL func_02091228(const u16 *name, u32 a1, u32 a2, u32 a3) {
    u32 len;
    if (name == 0) {
        return FALSE;
    }
    if (func_02075744() || data_02120454.p->state != 0) {
        return FALSE;
    }
    data_02120454.p->unk70 = a2;
    data_02120454.p->unk74 = a3;
    if (name == 0 || name[0] == 0) {
        len = 0;
    } else {
        func_020d5040(0, data_02120454.p->name, 0x34);
        if (func_0208f72c(name) <= 25) {
            len = func_0208f72c(name);
        } else {
            len = 25;
        }
        func_020d5058(name, data_02120454.p->name, len * 2);
    }
    data_02120454.p->name[len] = 0;
    if (func_0206f5d4() != 4) {
        func_020909c0(2, 0xffff1596);
        return FALSE;
    }
    func_02091b08(1);
    func_0209c728(data_02120454.p->unk68);
    return TRUE;
}

#pragma thumb reset
