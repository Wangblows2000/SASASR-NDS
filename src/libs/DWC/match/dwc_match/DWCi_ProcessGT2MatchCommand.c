#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

typedef struct {
    u8 magic[4];
    u32 unk4;
    u8 unk8;
    u8 unk9;
    u16 unkA;
    u32 unkC;
    u32 unk10;
} UnkHdr_02098a00;

s32 DWC_GetState(void);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
void DWCi_ProcessRecvMatchCommand(u8 type, u32 b, u32 c, u16 d, void *buf, s32 n);

void DWCi_ProcessGT2MatchCommand(const u8 *buf, s32 len) {
    UnkHdr_02098a00 h;
    u32 data[0x20];
    if (DWC_GetState() == 4 ||
        (DWC_GetState() == 5 && (DWCi_GetMatchCnt()->unk14 == 2 || DWCi_GetMatchCnt()->unk14 == 3))) {
        MI_CpuCopy8(buf, &h, 0x14);
        h.unk10 = *(volatile u32 *)&h.unk10;
        if (h.unk4 == 0x5a && len == h.unk9 + 0x14) {
            MI_CpuCopy8(buf + 0x14, data, h.unk9);
            DWCi_ProcessRecvMatchCommand(h.unk8, h.unk10, h.unkC, h.unkA, data, h.unk9 >> 2);
        }
    }
}

#pragma thumb reset
