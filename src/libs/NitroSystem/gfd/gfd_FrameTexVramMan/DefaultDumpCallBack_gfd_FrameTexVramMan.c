#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 total;
    u32 attr;
} UnkStruct_020c08e8;

void DefaultDumpCallBack_gfd_FrameTexVramMan(s32 i, u32 start, u32 end, u32 attr, u32 used, UnkStruct_020c08e8 *acc) {
    if (used != 0) {
        acc->total += end - start;
        acc->attr += attr;
    }
}

#pragma thumb reset
