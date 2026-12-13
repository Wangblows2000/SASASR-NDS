#include <nitro/types.h>

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkStruct_SockAddr;

s32 func_020b8a6c(void *s, void *buf, s32 len, s32 flags, UnkStruct_SockAddr *sa);

#pragma thumb on
s32 func_02077be0(void *s, void *buf, s32 len, s32 flags, UnkStruct_SockAddr *sa, u32 *salen) {
    sa->len = *salen;
    return func_020b8a6c(s, buf, len, flags, sa);
}
#pragma thumb reset
