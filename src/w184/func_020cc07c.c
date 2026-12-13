#include <nitro/types.h>
typedef struct { u8 pad[8]; void *arg; u8 pad2[0x3c]; } UnkStruct_020cc07c;
void func_020cb280(UnkStruct_020cc07c *o);
s32 func_020cbd1c(UnkStruct_020cc07c *o, s32 cmd, s32 n);
#pragma thumb on
void func_020cc07c(void *arg) {
    UnkStruct_020cc07c s;
    func_020cb280(&s);
    s.arg = arg;
    func_020cbd1c(&s, 0xc, 0);
}
#pragma thumb reset
