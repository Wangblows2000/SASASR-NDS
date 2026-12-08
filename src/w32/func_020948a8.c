#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u32 unk10;
    u32 unk14;
} UnkStruct_021205fc;

extern UnkStruct_021205fc data_021205fc;

void func_020b3094(void *p);
void func_02092300(void);
void func_020996cc(s32 a);
void func_020758ec(s32 a, u32 b, s32 c);
void func_02097bd4(void);
void func_02099760(void);
void func_02099ac8(void);
void func_02094480(s32 a);

void func_020948a8(void) {
    if (func_020996c0() == NULL) {
        return;
    }
    if (func_020996c0()->unk5E0 != NULL) {
        if (data_021205fc.unk14 == 0) {
            func_020b3094(func_020996c0()->unk5E0);
            func_020996c0()->unk5E0 = NULL;
        } else {
            data_021205fc.unk10 = 1;
        }
    }
    func_02092300();
    func_020996cc(0);
    if (data_021205fc.unkC != 0) {
        func_020758ec(4, data_021205fc.unkC, 0);
        data_021205fc.unkC = 0;
    }
    func_02097bd4();
    func_020996c0()->unk4C = 1;
    func_02099760();
    func_02099ac8();
    func_020996c0()->unk7C4 = 1;
    func_02094480(1);
}

#pragma thumb reset
