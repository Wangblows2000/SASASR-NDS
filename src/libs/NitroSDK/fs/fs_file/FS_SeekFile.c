#include <nitro/types.h>
typedef struct { u8 pad[0x10]; void *arg; } UnkStruct_020cb444;
void FSi_SendCommand(UnkStruct_020cb444 *o, s32 cmd, s32 n);
#pragma thumb on
void FS_SeekFile(UnkStruct_020cb444 *o, u32 a, u32 b) {
    u32 args[2];
    o->arg = args;
    args[0] = a;
    args[1] = b;
    FSi_SendCommand(o, 0xe, 1);
}
#pragma thumb reset
