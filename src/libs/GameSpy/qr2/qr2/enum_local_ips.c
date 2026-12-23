#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 b[4];
} UnkAddr_020b0d0c;

typedef struct {
    u8 pad[0xc];
    UnkAddr_020b0d0c **list;
} UnkHost_020b0d0c;

extern s32 num_local_ips;
extern UnkAddr_020b0d0c local_ip_list[];
UnkHost_020b0d0c *getlocalhost(void);

void enum_local_ips(void) {
    UnkHost_020b0d0c *h = getlocalhost();
    if (h == 0) {
        return;
    }
    for (num_local_ips = 0; num_local_ips < 5; num_local_ips++) {
        if (h->list[num_local_ips] == 0) {
            break;
        }
        {
            u8 *s = h->list[num_local_ips]->b;
            u8 *d = local_ip_list[num_local_ips].b;
            d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3];
        }
    }
}

#pragma thumb reset
