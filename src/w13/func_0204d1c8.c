#include <nitro/types.h>
#include "w13/rand.h"
#pragma thumb on
typedef struct { u32 a; u32 b; } UnkVar_0204d1c8;
typedef struct { u8 pad[0x14]; UnkVar_0204d1c8 f14; } UnkMsg_0204d1c8;
extern UnkG_w13 *data_027e0064;
void func_0206c61c(UnkVar_0204d1c8 *, UnkVar_0204d1c8 *);
void func_0206c784(UnkVar_0204d1c8 *);
void func_0204d1c8(void *o, UnkMsg_0204d1c8 *m) {
    UnkVar_0204d1c8 t;
    t.a = data_027e0064->fadc;
    t.b = 2;
    func_0206c61c(&m->f14, &t);
    func_0206c784(&t);
}
#pragma thumb reset
