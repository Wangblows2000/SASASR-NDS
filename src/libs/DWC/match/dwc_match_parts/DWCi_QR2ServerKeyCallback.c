#include <nitro/types.h>
#include "base.h"

typedef struct Slot Slot;
typedef struct UnkCtx_02098788 UnkCtx_02098788;

struct Slot {
    u8 id;
    u8 flag;
    u16 unk2;
    char *name;
    u32 unk8;
};

struct UnkCtx_02098788 {
    u8 pad0[0x28];
    u32 unk28;
};

#pragma thumb on

extern Slot sGameMatchKeys_dwc_match[];

u8 *DWCi_GetMatchCnt(void);
s32 DWCi_NodeInfoList_GetCount(void);
s32 DWCi_GetHostState(void);
void qr2_buffer_add_int(u32, u32);
void qr2_buffer_addA(u32, u32);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

void DWCi_QR2ServerKeyCallback(s32 key, u32 h) {
    s32 n;
    switch (key) {
    case 8:
        n = DWCi_NodeInfoList_GetCount() - 1;
        if (n < 0) {
            n = 0;
        }
        qr2_buffer_add_int(h, n);
        break;
    case 10:
        qr2_buffer_add_int(h, F8(0x17));
        break;
    case 0x32:
        qr2_buffer_add_int(h, F32(0x678));
        break;
    case 0x33:
        qr2_buffer_add_int(h, F8(0x15));
        break;
    case 0x34:
        qr2_buffer_add_int(h, 0x5a);
        break;
    case 0x35:
        qr2_buffer_add_int(h, 1);
        break;
    case 0x36:
        qr2_buffer_add_int(h, DWCi_GetHostState() == 2 ? F32(0x790) : 0);
        break;
    case 0x37:
        qr2_buffer_add_int(h, F8(0x16));
        break;
    case 0x38:
        n = ((UnkCtx_02098788 *)DWCi_GetMatchCnt())->unk28;
        qr2_buffer_add_int(h, n);
        break;
    default:
        n = key - 100;
        if (n >= 0 && n < 0x9a && sGameMatchKeys_dwc_match[n].id != 0) {
            if (sGameMatchKeys_dwc_match[n].flag != 0) {
                qr2_buffer_addA(h, sGameMatchKeys_dwc_match[n].unk8);
            } else {
                qr2_buffer_add_int(h, *(u32 *)sGameMatchKeys_dwc_match[n].unk8);
            }
        }
        break;
    }
}

#pragma thumb reset
