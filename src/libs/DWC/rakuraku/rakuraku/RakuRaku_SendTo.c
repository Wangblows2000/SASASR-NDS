// cc: 2.0/sp2p3
#include <nitro/types.h>

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkStruct_SockAddr;

s32 SOC_SendTo(void *s, const void *buf, s32 len, s32 flags, const UnkStruct_SockAddr *sa);

#pragma thumb on
s32 RakuRaku_SendTo(void *s, const UnkStruct_SockAddr *sa, s32 unused, const void *buf, s32 len) {
    s32 r = SOC_SendTo(s, buf, len, 0, sa); if (r < 0) { return -4; } return r;
}
#pragma thumb reset
