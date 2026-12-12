#include <nitro/types.h>
#include <w31/ctx454.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u8 pad4[0x12];
    u8 unk16;
} UnkEnt_020916c4;

extern void *data_0212047c[32];
BOOL func_0209231c(void);
BOOL func_02075744(void);
s32 func_02099778(void);
void func_02094480(u32);
void func_02092300(void);
void func_02091b08(s32);
void func_02094008(void);
void func_02099760(void);
void func_020996cc(u32);
void func_020948a8(void);
void func_020ad70c(u32);
UnkEnt_020916c4 *func_020999a4(s32);
void func_02091e90(u32, u32, u32, u8);
s32 func_020918f8(void);

s32 func_020916c4(void) {
    s32 found = FALSE;
    s32 i;
    UnkCtx_02120454 *p;
    ((u8 *)data_02120454.p)[0xb05] = 1;
    if (func_0209231c()) {
        return 1;
    }
    if (data_02120454.p == NULL || func_02075744() ||
        (data_02120454.p->state != 4 && data_02120454.p->state != 5)) {
        return -1;
    }
    for (i = 0; i < 32; i++) {
        if (data_0212047c[i] != NULL) {
            found = TRUE;
            break;
        }
    }
    if (!found) {
        func_02099778();
        func_02094480(1);
        func_02092300();
        func_02091b08(3);
        func_02094008();
        func_02099760();
        func_020996cc(0);
        func_020948a8();
        return 1;
    }
    ((u8 *)data_02120454.p)[0x2d] = 1;
    func_020ad70c(data_02120454.p->unk0);
    while (func_02099778() > 1) {
        for (i = 0; i < func_02099778(); i++) {
            UnkEnt_020916c4 *e = func_020999a4(i);
            if (e->unk0 != data_02120454.p->unk64) {
                func_02091e90(0, 0, 1, e->unk16);
            }
        }
    }
    ((u8 *)data_02120454.p)[0x2d] = 0;
    func_02099760();
    func_020996cc(0);
    func_020948a8();
    if (func_020918f8() != 3) {
        func_02092300();
        func_02091b08(3);
        func_02094008();
    }
    return 0;
}

#pragma thumb reset
