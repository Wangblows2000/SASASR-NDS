#include <nitro/types.h>

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkStruct_SockAddr;

s32 SOC_SendTo(void *s, const void *buf, s32 len, s32 flags, const UnkStruct_SockAddr *sa);

#pragma thumb on
s32 AOSS_SendTo(void *s, const void *buf, s32 len, s32 flags, UnkStruct_SockAddr *sa, u32 salen) {
    sa->len = salen;
    return SOC_SendTo(s, buf, len, flags, sa);
}
#pragma thumb reset
