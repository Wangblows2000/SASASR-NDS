#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u32 f4; void *f8; } UnkEnt_0204a4f4;
typedef struct {
    u8 pad[0x91c];
    s32 f91c;
    UnkEnt_0204a4f4 ents[4];
} UnkStruct_0204a4f4;
extern void *data_027e018c;
void *func_02042fb4(void *);
s32 func_020434ac(void *);
void func_020d5174(void *, s32, u32);
void func_0204561c(void *, s32);
void func_0204a4f4(UnkStruct_0204a4f4 *o, s32 x) {
    void *n;
    u32 i;
    n = func_02042fb4(data_027e018c);
    if (n != NULL && func_020434ac(n) == 2) {
        o->f91c = 1;
        for (i = 0; i < 4; i++) {
            o->ents[i].f4 = 0;
            func_020d5174(o->ents[i].f8, 0, 4);
        }
        func_0204561c(func_02042fb4(data_027e018c), x);
    }
}
#pragma thumb reset
