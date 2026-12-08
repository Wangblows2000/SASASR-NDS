#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

typedef struct {
    u8 unk0;
    u8 pad1;
    u16 unk2;
    u32 unk4;
    u32 unk8;
} UnkStruct_02094e1c;

s32 func_020af190(u32 a, s32 b, s32 c);
void func_020b31b4(void *p, s32 a, u16 b, u32 c);
BOOL func_02097da8(void);
s32 func_020ad76c(u32 a);
s32 func_020b004c(s32 a, u32 b, u8 c, void *d, void *e, UnkStruct_02094e1c *f);
void func_02098b08(void);
void func_02098b0c(void);

s32 func_02094e1c(UnkStruct_02094e1c *p) {
    s32 i;
    s32 r;
    W32Obj *o;
    if (p->unk0 == 0) {
        o = func_020996c0();
        func_020b31b4(o->unk5E0, func_020af190(p->unk4, 0, 0), p->unk2, p->unk8);
        if (func_02097da8()) {
            return 2;
        }
    }
    for (i = 0; i < 1; i++) {
        r = func_020b004c(func_020ad76c(*func_020996c0()->unk4), p->unk8, p->unk0,
                          func_02098b08, func_02098b0c, p);
        if (r == 0 || r != 3) {
            break;
        }
    }
    return r;
}

#pragma thumb reset
