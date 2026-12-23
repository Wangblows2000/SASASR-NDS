/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 g_buckets[];
extern u8 sDoubleResult_gbucket[];

s32 bfloat(s32 p0, s32 p1) {
    *(u32 *)((u8 *)g_buckets + 0x8) = p0;
    *(u32 *)((u8 *)g_buckets + 0xc) = p1;
    return (s32)sDoubleResult_gbucket;
}

#pragma thumb reset
