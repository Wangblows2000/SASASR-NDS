#include <nitro/types.h>
typedef struct {
    u32 a;
    u32 b;
} UnkVar_0206c6bc;
typedef struct {
    u32 p;
} UnkStr_0206c6bc;
void func_0206c1c0(UnkVar_0206c6bc *v);
void func_0206c198(UnkVar_0206c6bc *v);
UnkStr_0206c6bc *func_0206c5ec(UnkStr_0206c6bc *out, s32 x);
#pragma thumb on
void func_0206c6bc(UnkVar_0206c6bc *v, s32 x) {
    UnkStr_0206c6bc s;
    func_0206c1c0(v);
    v->b = 5;
    func_0206c5ec(&s, x);
    v->a = s.p;
    func_0206c198(v);
}
#pragma thumb reset
