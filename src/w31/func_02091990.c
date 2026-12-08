#include <nitro/types.h>
#include <w31/ctx454.h>

#pragma thumb on

u32 func_0208f65c(u32);
u32 func_020af190(u32, u16, u32);
s32 func_020ad4f8(UnkCtx_02120454 *, u32, u32, u32, void *);
BOOL func_02091bf8(void);
void func_020ad53c(u32, void *);
void func_020ad770(u32, void *);
void func_02092278(void);
void func_02093b40(void);
void func_02093aa0(void);

s32 func_02091990(void) {
    s32 r;
    UnkCtx_02120454 *q;
    u16 k;
    u32 h;
    if (data_02120454.p->unk0 != 0) {
        return 0;
    }
    k = func_0208f65c(0x4000) + 0xc000;
    q = data_02120454.p;
    h = func_020af190(0, k, 0);
    r = func_020ad4f8(data_02120454.p, h, q->unk14, q->unk18, func_02092278);
    if (func_02091bf8()) {
        return r;
    }
    func_020ad53c(data_02120454.p->unk0, func_02093b40);
    func_020ad770(data_02120454.p->unk0, func_02093aa0);
    return r;
}

#pragma thumb reset
