#include <nitro/types.h>
#include "w15/var.h"
typedef struct {
    u8 pad0[0x24];
    s32 state;
} UnkVm_0206c278;
extern UnkVar_w15 data_0210afd8;
s32 func_0206b4d4(UnkVm_0206c278 *vm, void *out, s32 a);
#pragma thumb on
s32 func_0206c278(UnkVm_0206c278 *vm, void *out, s32 a) {
    switch (vm->state) {
    case 0:
    case 3:
        func_0206c61c(out, &data_0210afd8);
        return 0;
    case 4:
    default:
        return func_0206b4d4(vm, out, a);
    }
}
#pragma thumb reset
