#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 a; u32 b; } UnkVar_0204d2ac;
typedef struct { u8 pad[0xacc]; u32 arr[4]; } UnkG_0204d2ac;
typedef struct { s32 f0; } UnkArgs_0204d2ac;
typedef struct { u8 pad[0xc]; UnkArgs_0204d2ac *fc; u32 f10; UnkVar_0204d2ac f14; } UnkMsg_0204d2ac;
extern UnkG_0204d2ac *data_027e0064;
void func_0206c61c(UnkVar_0204d2ac *, UnkVar_0204d2ac *);
void func_0206c784(UnkVar_0204d2ac *);
void func_0204d2ac(void *o, UnkMsg_0204d2ac *m) {
    UnkVar_0204d2ac t;
    t.a = data_027e0064->arr[m->fc->f0];
    t.b = 2;
    func_0206c61c(&m->f14, &t);
    func_0206c784(&t);
}
#pragma thumb reset
