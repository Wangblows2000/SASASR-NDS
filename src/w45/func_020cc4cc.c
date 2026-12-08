#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
} UnkStruct_0212947c;

extern UnkStruct_0212947c data_0212947c;
void func_020c959c(u16 v);
void func_020c95e4(u16 v);

s32 func_020cc4cc(void *arc, u32 cmd) {
    switch (cmd) {
    case 9:
        func_020c959c(data_0212947c.unk4);
        return 0;
    case 10:
        func_020c95e4(data_0212947c.unk4);
        return 0;
    case 1:
        return 4;
    default:
        return 0x102;
    }
}

#pragma thumb reset
