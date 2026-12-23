/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 g_buckets[];
extern u8 sIntResult_gbucket[];

s32 bint(s32 p0) {
    *(u32 *)((u8 *)g_buckets + 0x4) = p0;
    return (s32)sIntResult_gbucket;
}

#pragma thumb reset
