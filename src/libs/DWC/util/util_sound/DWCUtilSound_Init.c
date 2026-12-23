#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0[0xa0];
    u8 fa0[4];
    u32 fa4;
    u32 fa8;
} UnkStruct_02120368;

extern UnkStruct_02120368 *sWork_util_sound;
extern u8 data_0210e290[];
void *DWCUtilHeap_Alloc(u32 size, u32 align);
u32 DWCUtilFile_Load(void *a, u32 *out, s32 n);
void NNS_SndInit(void);
void NNS_SndArcInitOnMemory(void *a, u32 b);
void NNS_SndArcPlayerSetup(s32 a);
void NNS_SndHandleInit(void *p);
void NNS_SndPlayerSetPlayerVolume(s32 ch, s32 v);
void NNS_SndPlayerSetPlayableSeqCount(s32 ch, s32 v);
void NNS_SndPlayerSetAllocatableChannel(s32 ch, s32 v);
u32 DWCUtilTask_Add(s32 a, void (*cb)(void), s32 b, s32 c);
void DWCUtilSound_Main(void);

void DWCUtilSound_Init(void) {
    u32 tmp;
    s32 i;
    sWork_util_sound = DWCUtilHeap_Alloc(0xac, 4);
    sWork_util_sound->fa4 = DWCUtilFile_Load(data_0210e290, &tmp, 0x20);
    NNS_SndInit();
    NNS_SndArcInitOnMemory(sWork_util_sound, sWork_util_sound->fa4);
    NNS_SndArcPlayerSetup(0);
    NNS_SndHandleInit(sWork_util_sound->fa0);
    for (i = 0; i < 32; i++) {
        NNS_SndPlayerSetPlayerVolume(i, 0x7f);
        NNS_SndPlayerSetPlayableSeqCount(i, 1);
        NNS_SndPlayerSetAllocatableChannel(i, 0);
    }
    sWork_util_sound->fa8 = DWCUtilTask_Add(0, DWCUtilSound_Main, 0, 200);
}

#pragma thumb reset
