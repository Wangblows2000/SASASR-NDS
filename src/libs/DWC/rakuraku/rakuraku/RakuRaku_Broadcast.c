// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u8 f4;
    u8 f5;
    u16 f6;
    s32 f8;
} UnkStruct_02079838;

u32 SOCL_GetHostID(void);
void SOC_U32to4U8(u32 v, void *out);
void RakuRaku_SendTo(void *a, u8 *hdr, UnkStruct_02079838 *s, void *b, void *c);

void RakuRaku_Broadcast(void *a, void *b, void *c) {
    UnkStruct_02079838 s;
    s.f4 = 8;
    s.f5 = 2;
    s.f8 = -1;
    s.f6 = 0x1e6;
    SOC_U32to4U8(SOCL_GetHostID(), &s.f0);
    RakuRaku_SendTo(a, &s.f4, &s, b, c);
}

#pragma thumb reset
