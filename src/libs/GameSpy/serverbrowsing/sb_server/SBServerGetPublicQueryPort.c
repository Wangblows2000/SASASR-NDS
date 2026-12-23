#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[4];
    u16 v;
} UnkStruct_020b2990;

u16 SBServerGetPublicQueryPort(UnkStruct_020b2990 *p) {
    return (u16)(((p->v >> 8) & 0xff) | ((p->v << 8) & 0xff00));
}

#pragma thumb reset
