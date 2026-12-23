#include <nitro/types.h>
typedef struct { u8 pad[8]; u32 v8; u8 pad2[0x18]; u16 v24; } UnkStruct_020cb594;
typedef struct { u32 a; u16 b; u16 c; u32 d; } UnkStruct_020cb594_arg;
void FS_SeekDir(UnkStruct_020cb594 *o, UnkStruct_020cb594_arg *a);
#pragma thumb on
void FS_RewindDir(UnkStruct_020cb594 *o) {
    UnkStruct_020cb594_arg a;
    a.a = o->v8;
    a.b = o->v24;
    a.d = 0;
    a.c = 0;
    FS_SeekDir(o, &a);
}
#pragma thumb reset
