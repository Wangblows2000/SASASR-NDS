// cc: 2.0/sp2p3
#include <nitro/types.h>

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkStruct_SockAddr;

s32 func_020b8ad8(void *s, const void *buf, s32 len, s32 flags, const UnkStruct_SockAddr *sa);

#pragma thumb on
s32 func_02079820(void *s, const UnkStruct_SockAddr *sa, s32 unused, const void *buf, s32 len) {
    s32 r = func_020b8ad8(s, buf, len, 0, sa); if (r < 0) { return -4; } return r;
}
#pragma thumb reset
