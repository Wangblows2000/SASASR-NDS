#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0204f808 {
    u8 pad[0x31b6];
    u8 f31b6;
} UnkStruct_0204f808;

typedef struct UnkObj_0204f808 {
    u8 pad[0x14];
    u8 f14[4];
} UnkObj_0204f808;

extern void *data_027e018c;
s32 func_02042fb8(void *m);
UnkStruct_0204f808 *func_02042ec8(void *m);
void func_0206c650(void *p, u8 v);

void func_0204f808(void *p0, UnkObj_0204f808 *p1) {
    if (func_02042fb8(data_027e018c) == 3) {
        u8 v = func_02042ec8(data_027e018c)->f31b6;
        func_0206c650(p1->f14, v);
    }
}

#pragma thumb reset
