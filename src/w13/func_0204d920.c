#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0, f4, f8, fc, f10, f14, f18; } UnkStruct_0204d920;
extern void *data_0211847c;
UnkStruct_0204d920 *func_0204aedc(void *);
void func_02023614(UnkStruct_0204d920 *);
void func_0204d920(void) {
    UnkStruct_0204d920 t;
    UnkStruct_0204d920 *p = func_0204aedc(data_0211847c);
    t.f0 = p->f0;
    t.f4 = p->f4;
    t.f8 = p->f8;
    t.fc = p->fc;
    t.f10 = p->f10;
    t.f14 = p->f14;
    t.f18 = p->f18;
    func_02023614(&t);
}
#pragma thumb reset
