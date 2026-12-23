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
} UnkHdr_02098a70;

extern u8 data_0210ed28[];

s32 DWC_GetState(void);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
s32 strncmp(const void *a, const void *b, u32 n);
BOOL DWCi_ProcessRecvMatchCommand(u8 type, u32 b, u32 c, u16 d, void *buf, s32 n);

void DWCi_QR2ClientMsgCallback(const u8 *buf, s32 len) {
    s32 off = 0;
    const u8 *p;
    UnkHdr_02098a70 h;
    u32 data[0x20];
    if (DWC_GetState() == 4 ||
        (DWC_GetState() == 5 && (DWCi_GetMatchCnt()->unk14 == 2 || DWCi_GetMatchCnt()->unk14 == 3))) {
        if (len >= 0x14) {
            p = buf;
            p += 0x14;
            do {
                MI_CpuCopy8(buf, &h, 0x14);
                h.unk10 = *(volatile u32 *)&h.unk10;
                if (strncmp(&h, data_0210ed28, 4) != 0) {
                    break;
                }
                if (h.unk4 != 0x5a) {
                    break;
                }
                MI_CpuCopy8(p, data, h.unk9);
                if (!DWCi_ProcessRecvMatchCommand(h.unk8, h.unk10, h.unkC, h.unkA, data, h.unk9 >> 2)) {
                    break;
                }
                off += h.unk9 + 0x14;
            } while (off + 0x14 <= len);
        }
    }
}

#pragma thumb reset
