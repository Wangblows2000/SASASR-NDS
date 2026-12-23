#include <nitro/types.h>

#pragma thumb on

typedef struct UnkSub_020d1adc {
    u8 data[0xe4];             /* 0x000 */
    u8 pad[0x5ca - 0xe4];
    u8 active;                 /* 0x5ca */
    u8 pad5cb[0x5d4 - 0x5cb];
} UnkSub_020d1adc;

typedef struct UnkWm_020d1adc {
    u8 pad0[0x14e4];
    u32 state[16];             /* 0x14e4 */
    s8 group[16];              /* 0x1524 (entry 0 unused) */
    u8 pad1534[0x1788 - 0x1534];
    UnkSub_020d1adc sub[16];   /* 0x1788 */
} UnkWm_020d1adc;

typedef struct UnkReq_020d1adc {
    u8 type;
    u8 pad;
    s16 id;
    u16 f4;
} UnkReq_020d1adc;

extern UnkWm_020d1adc *gMBParentWork;
extern u8 sLastSentFileInfo_mb_parent;

void MI_CpuFill8(void *dst, u32 val, u32 len);
void *MBi_MakeParentSendBuffer(UnkReq_020d1adc *req, UnkWm_020d1adc *p);
void MI_CpuCopy8(const void *src, void *dst, u32 len);
int MBi_FlushAndSendMP(u32 cmd, u32 mask, UnkWm_020d1adc *p);

int MBi_CommParentSendDLFileInfo(void) {
    u8 cnt[16];
    UnkReq_020d1adc req;
    u16 i;
    UnkWm_020d1adc *p;
    s8 found = -1;
    u16 mask = 0;
    u8 j;
    u8 k;
    void *dst;

    MI_CpuFill8(cnt, 0, 16);
    p = gMBParentWork;
    for (i = 1; i <= 15; i++) {
        if (p->state[i] == 5) {
            cnt[p->group[i + 1]]++;
        }
    }
    k = sLastSentFileInfo_mb_parent;
    for (j = 0; j < 16; j++) {
        k = (u8)((k + 1) % 16);
        if (p->sub[k].active && cnt[k]) {
            found = (s8)k;
            break;
        }
    }
    if (found == -1) {
        return 0x15;
    }
    sLastSentFileInfo_mb_parent = found;
    for (i = 1; i <= 15; i++) {
        if (p->state[i] == 5 && found == p->group[i + 1]) {
            mask |= (u16)(1 << i);
        }
    }
    req.type = 3;
    req.id = found;
    dst = MBi_MakeParentSendBuffer(&req, p);
    if (dst) {
        MI_CpuCopy8(&gMBParentWork->sub[found], dst, 0xe4);
    }
    return MBi_FlushAndSendMP(0xea, mask, gMBParentWork);
}

#pragma thumb reset
