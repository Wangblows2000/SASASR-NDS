#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u32 f4; void *f8; } UnkEnt_0204a2fc;
typedef struct {
    u8 pad[0x79c];
    u8 arr0[0x10][0xc];
    u8 arr1[0x10][0xc];
    u8 pad91c[4];
    UnkEnt_0204a2fc ents[4];
} UnkStruct_0204a2fc;
extern void *data_027e018c;
void func_02038350(void *);
void *func_02043154(void *);
void func_02042734(void *, UnkEnt_0204a2fc *, s32, s32);
void func_0204a2ec(void *);
void func_020ea574(void *, u32, u32, void (*)(void *));
UnkStruct_0204a2fc *func_0204a2fc(UnkStruct_0204a2fc *o) {
    u32 i;
    for (i = 0; i < 4; i++) {
        func_02038350(o->ents[i].f8);
        func_02042734(func_02043154(data_027e018c), &o->ents[i], 0, 0);
    }
    func_020ea574(o->arr1, 0x10, 0xc, func_0204a2ec);
    func_020ea574(o->arr0, 0x10, 0xc, func_0204a2ec);
    return o;
}
#pragma thumb reset
