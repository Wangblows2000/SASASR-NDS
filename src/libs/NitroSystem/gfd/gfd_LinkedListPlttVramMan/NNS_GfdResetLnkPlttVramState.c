// bss: 0x02124164-0x02124168
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02124164 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkc;
    u32 unk10;
} UnkStruct_02124164;

u32 mgr_gfd_LinkedListPlttVramMan = 0;
extern u32 data_02124168;
u32 NNSi_GfdInitLnkVramBlockPool(u32 p0, u32 p1);
void NNSi_GfdInitLnkVramMan(void *mgr);
void NNSi_GfdAddNewFreeBlock(void *mgr, void *list, u32 addr, u32 size);
void NNSi_GfdMergeAllFreeBlocks(void *mgr, void *list);

#define MGR ((UnkStruct_02124164 *)&mgr_gfd_LinkedListPlttVramMan)

void NNS_GfdResetLnkPlttVramState(void) {
    MGR->unk4 = NNSi_GfdInitLnkVramBlockPool(MGR->unkc, MGR->unk10 >> 4);
    NNSi_GfdInitLnkVramMan(&mgr_gfd_LinkedListPlttVramMan);
    NNSi_GfdAddNewFreeBlock(&mgr_gfd_LinkedListPlttVramMan, &data_02124168, 0, MGR->unk8);
    NNSi_GfdMergeAllFreeBlocks(&mgr_gfd_LinkedListPlttVramMan, &data_02124168);
}

#pragma thumb reset
