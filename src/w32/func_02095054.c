#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

typedef struct {
    u8 magic[4];
    u32 unk4;
    u8 unk8;
    u8 unk9;
    u16 unkA;
    u32 unkC;
    u32 unk10;
    u32 data[0x20];
} UnkStruct_02094fec;

void func_02094fec(UnkStruct_02094fec *dst, u8 type, const void *src, s32 n);
s32 func_020af190(u32 a, s32 b, s32 c);
s32 func_020b317c(void *p, s32 a, u32 b, UnkStruct_02094fec *buf, s32 len);

void func_02095054(u8 type, u32 a, u32 b, const void *src, s32 n) {
    UnkStruct_02094fec buf;
    s32 i;
    s32 r;
    W32Obj *o;
    func_02094fec(&buf, type, src, n);
    for (i = 0; i < 1; i++) {
        o = func_020996c0();
        r = func_020b317c(o->unk5E0, func_020af190(a, 0, 0), b, &buf, buf.unk9 + 0x14);
        if (r == 0 || r != 2) {
            break;
        }
    }
}

#pragma thumb reset
