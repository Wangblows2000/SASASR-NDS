#include <nitro/types.h>
#include <w55/wlobj.h>

#pragma thumb on

void func_02075730(void);
void func_020d5174(void *dst, u8 val, u32 n);
void func_0206f3d8(void *p, s32 a, s32 b, s32 c);
void func_0206f434(void);
BOOL func_02044088(UnkStruct_wlobj *p);
void func_02044104(UnkStruct_wlobj *p);
void func_0206f518(void);
void func_020d6ec8(s32 n);
BOOL func_0206f4e4(void);
s32 func_0206f5d4(void);
BOOL func_0206f814(void *info);

BOOL func_0204435c(UnkStruct_wlobj *p) {
    if (p->f31b8 != 9) {
        p->f31b8 = 0;
        p->f31bc = 0;
    }
    func_02075730();
    p->f10 = 3;
    func_020d5174(p->f3360, 0, 0x10);
    func_0206f3d8(p->f31c4, 2, 1, 0x14);
    func_0206f434();
    if (func_02044088(p)) {
        func_02044104(p);
        return FALSE;
    }
    do {
        func_0206f518();
        if (func_02044088(p)) {
            break;
        }
        func_020d6ec8(4);
        if (func_0206f4e4()) {
            break;
        }
    } while (!p->f31b6);
    if (p->f31b8 || func_02044088(p)) {
        func_02044104(p);
        return FALSE;
    }
    if (p->f31b6) {
        return FALSE;
    }
    if (func_0206f5d4() != 4) {
        if (func_02044088(p)) {
            func_02044104(p);
        }
        return FALSE;
    }
    if (func_0206f814(&p->info)) {
        switch (p->info.type) {
        case 0:
        case 1:
        case 2:
            break;
        default:
            p->info.f16 = 0;
            break;
        }
    } else {
        func_020d5174(&p->info, 0, 0x40);
    }
    return TRUE;
}

#pragma thumb reset
