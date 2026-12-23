#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0xc];
    u16 v;
} UnkStruct_020b29c4;

u16 SBServerGetPrivateQueryPort(UnkStruct_020b29c4 *p) {
    return (u16)(((p->v >> 8) & 0xff) | ((p->v << 8) & 0xff00));
}

#pragma thumb reset
