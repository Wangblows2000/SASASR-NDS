#include <nitro/types.h>
typedef struct {
    s32 a;
    s32 type;
} UnkVar_0206cc28;
typedef struct {
    s32 n;
} UnkTab_0206cc28;
typedef struct {
    u32 a;
} UnkVal_0206cc28;
void func_0206ceb4(void *self, void *vm, s32 n);
void func_0206cf2c(void *self, void *vm, s32 i, UnkVar_0206cc28 *v);
void func_0206c784(UnkVar_0206cc28 *v);
#pragma thumb on
BOOL func_0206cc28(void *self, UnkVal_0206cc28 v, void *vm) {
    UnkTab_0206cc28 *t = (UnkTab_0206cc28 *)v.a;
    s32 i;
    UnkVar_0206cc28 tmp;
    func_0206ceb4(self, vm, t->n);
    for (i = 0; i < t->n; i++) {
        tmp.type = 2;
        tmp.a = i;
        func_0206cf2c(self, vm, i, &tmp);
        func_0206c784(&tmp);
    }
    return TRUE;
}
#pragma thumb reset
