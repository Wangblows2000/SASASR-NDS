#include <nitro/types.h>

#pragma thumb on

void func_02018248(void);
u32 func_020434ac(void *);
void func_02042434(u32, void *);

typedef struct {
    u8 pad0[4];
    u32 unk4;
    u8 pad8[0x3f08 - 8];
    u32 unk3f08;
    u8 pad3f0c[0x3f14 - 0x3f0c];
    u8 unk3f14;
} UnkStruct_02045c5c;

void func_02045c5c(UnkStruct_02045c5c *o) {
    if (o->unk3f14 == 0) {
        func_02018248();
        if (func_020434ac(o) == 4 && o->unk3f08 == 0 && *(volatile u32 *)((u8 *)o + 0x3f08) == 0) {
            func_02042434(o->unk4, o);
        }
    }
}

#pragma thumb reset
