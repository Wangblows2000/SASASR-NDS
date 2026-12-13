#include <nitro/types.h>
typedef struct { u8 pad[0x34]; u16 mode; u16 pad36; u16 x; u16 y; u8 id; u8 pad3d[3]; u8 b40; u8 b41; } UnkStruct_020c676c;
typedef struct { UnkStruct_020c676c *obj; } UnkHandle_020c676c;
void func_020d9064(u8 id, s32 a);
#pragma thumb on
void func_020c67c4(UnkStruct_020c676c * volatile *h, s32 a) {
    if (*h) func_020d9064((*h)->id, a);
}
#pragma thumb reset
