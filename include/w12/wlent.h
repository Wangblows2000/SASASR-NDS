#ifndef W12_WLENT_H
#define W12_WLENT_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u8 pad0[4];
    u32 unk4;
    u8 pad8[0x53 - 8];
    u8 flags53;
    u8 pad54[4];
    u8 data58[0x70];
} UnkStruct_wlent;

typedef struct {
    u8 pad0[0x3eb0];
    UnkStruct_wlent *ents[16];
    u32 count;
} UnkStruct_wlents;

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32);
void MIi_CpuCopyFast(const void *, void *, u32);

#ifdef __cplusplus
}
#endif
#endif
