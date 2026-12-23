#include <nitro/types.h>
typedef struct { u8 pad[0x10]; void *arg; } UnkStruct_020cb3c4;
void FSi_SendCommand(UnkStruct_020cb3c4 *o, s32 cmd, s32 n);
#pragma thumb on
void FS_SetSeekCache(UnkStruct_020cb3c4 *o, u32 a, u32 b) {
    u32 args[2];
    o->arg = args;
    args[0] = a;
    args[1] = b;
    FSi_SendCommand(o, 0x22, 1);
}
#pragma thumb reset
