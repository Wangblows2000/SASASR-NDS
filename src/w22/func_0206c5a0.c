#include <nitro/types.h>
typedef struct {
    u32 a;
    u32 b;
} UnkVar_0206c5a0;
typedef struct { u32 w; } UnkW_0206c5a0;
typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    UnkW_0206c5a0 *fc;
    u8 *f10;
    u16 cap;
    u16 sp;
} UnkVm_0206c5a0;
void func_0206c460(UnkVm_0206c5a0 *vm);
void func_0206c1e8(u32 a, u32 b);
#pragma thumb on
void func_0206c5a0(UnkVm_0206c5a0 *vm, const UnkVar_0206c5a0 *v) {
    func_0206c460(vm);
    func_0206c1e8(v->a, v->b);
    vm->fc[vm->sp] = *(UnkW_0206c5a0 *)v;
    vm->f10[vm->sp] = v->b;
    vm->sp++;
}
#pragma thumb reset
