#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    void *list;
} UnkCtx_020b36a0;

s32 ArrayLength(void *list);
void **ArrayNth(void *list, s32 i);
u32 SBServerGetPublicInetAddress(void *p);
u16 SBServerGetPublicQueryPortNBO(void *p);

s32 SBServerListFindServerByIP(UnkCtx_020b36a0 *c, u32 addr, u16 port) {
    s32 n;
    void *p;
    s32 i;
    n = ArrayLength(c->list);
    for (i = 0; i < n; i++) {
        p = *ArrayNth(c->list, i);
        if (addr == SBServerGetPublicInetAddress(p) && port == SBServerGetPublicQueryPortNBO(p)) {
            return i;
        }
    }
    return -1;
}

#pragma thumb reset
