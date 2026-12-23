// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

void AOSS_WriteHeader(AossPacketHeader *h, s32 a, s32 b, s32 c, s8 d, s8 e, const void *key) {
    h->version = ((u16 (*)(u16))AOSS_HToNs)(1);
    h->unk_2 = 0;
    h->unk_4 = 0;
    h->type = ((u16 (*)(u16))AOSS_HToNs)(a);
    h->unk_8 = 0;
    h->bodyLength = ((u16 (*)(u16))AOSS_HToNs)(b);
    h->flags = ((u16 (*)(u16))AOSS_HToNs)(c);
    h->checksum = d;
    h->protocol = e;
    AOSS_MemCpy((s32)((u8 *)&h->id), (s32)key, 8);
}

#pragma thumb reset
