#include <nitro/types.h>
typedef struct { s32 a; s32 b; } UnkPair_020c77f0;
typedef struct { u8 pad[0x7c]; UnkPair_020c77f0 v; } UnkStruct_020c77f0;
extern UnkStruct_020c77f0 *data_02126df4;
#pragma thumb on
void func_020c77f0(UnkPair_020c77f0 *out) {
    *out = data_02126df4->v;
}
#pragma thumb reset
