#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 total;
    u32 attr;
} UnkStruct_020c0904;

void DefaultDumpCallBack_gfd_FrameTexVramMan(s32 i, u32 start, u32 end, u32 attr, u32 used, UnkStruct_020c0904 *acc);
void NNS_GfdDumpFrmTexVramManagerEx(void (*cb)(s32, u32, u32, u32, u32, UnkStruct_020c0904 *), UnkStruct_020c0904 *arg);

void NNS_GfdDumpFrmTexVramManager(void) {
    UnkStruct_020c0904 acc;
    __clear(&acc, sizeof(acc));
    NNS_GfdDumpFrmTexVramManagerEx(DefaultDumpCallBack_gfd_FrameTexVramMan, &acc);
}

#pragma thumb reset
