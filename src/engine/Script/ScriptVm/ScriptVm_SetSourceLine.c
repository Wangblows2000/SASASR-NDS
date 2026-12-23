#include <nitro/types.h>
typedef struct {
    u8 pad0[0x2c];
    u32 f2c;
} UnkCode_0206ca64;
typedef struct {
    u32 f0;
    u32 f4;
    UnkCode_0206ca64 *f8;
    u8 padc[0x10];
    u32 f1c;
    s32 f20;
} UnkVm_0206ca64;
u32 ScriptData_ReadU32(u8 **pp);
#pragma thumb on
void ScriptVm_SetSourceLine(UnkVm_0206ca64 *vm, s32 idx, s32 x) {
    u8 *p;
    vm->f20 = x;
    if (idx != -1 && vm->f8 != NULL) {
        p = (u8 *)vm->f8 + vm->f8->f2c + idx * 4;
        vm->f1c = (u32)vm->f8 + ScriptData_ReadU32(&p);
    }
}
#pragma thumb reset
