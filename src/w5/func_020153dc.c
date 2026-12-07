#include <nitro/types.h>
typedef struct { u8 data[0xc]; } UnkStruct_020153dc_e;
typedef struct {
    u8 pad0[0x40];
    UnkStruct_020153dc_e e[0x40];
    u8 pad340[0x358 - 0x340];
    u64 v;
} UnkStruct_020153dc;
void func_020751e4(UnkStruct_020153dc *p);
u64 func_02075388(UnkStruct_020153dc *p);
BOOL func_020751c8(UnkStruct_020153dc_e *e);
BOOL func_02074da8(UnkStruct_020153dc_e *e);
void func_02074e94(UnkStruct_020153dc_e *e);
void func_020752f4(UnkStruct_020153dc *p);

#pragma thumb on
BOOL func_020153dc(UnkStruct_020153dc *p) {
    u32 i;
    func_020751e4(p);
    p->v = func_02075388(p);
    for (i = 0; i < 0x40; i++) {
        if (func_020751c8(&p->e[i]) && func_02074da8(&p->e[i])) {
            func_02074e94(&p->e[i]);
        }
    }
    func_020752f4(p);
    return TRUE;
}
#pragma thumb reset
