#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x4c];
    u8 f4c[4];
} UnkStruct_020b317c;

u32 inet_addr(const char *name);
s32 SBSendMessageToServer(void *p, u32 addr, u16 port, u32 d, u32 e);

s32 ServerBrowserSendMessageToServer(UnkStruct_020b317c *m, const char *host, u16 port, u32 d, u32 e) {
    return SBSendMessageToServer(m->f4c, inet_addr(host), (u16)(((port >> 8) & 0xff) | ((port << 8) & 0xff00)), d, e);
}

#pragma thumb reset
