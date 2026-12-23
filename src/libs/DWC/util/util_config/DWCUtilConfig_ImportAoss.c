#include <nitro/types.h>
#include <w62/wcfg.h>

#pragma thumb on

typedef struct {
    u8 f0[6];
    u8 f6[6];
    u8 fc[6];
    u8 f12[6];
    u8 f18[0x21];
    u8 f39[0xe];
    u8 f47[0xe];
    u8 f55[0xe];
    u8 f63[0xe];
    u8 f71[0x20];
} UnkCfg_02088ee0;

void DWCUtilConfig_ImportAoss(const UnkCfg_02088ee0 *c) {
    W62WifiSet *s = &sWork_util_config->s;

    MI_CpuFill8(s->f0, 0, 0xef);
    MI_CpuCopy8(c->f0, s->fd1, 5);
    MI_CpuCopy8(c->f6, s->fd6, 5);
    MI_CpuCopy8(c->fc, s->fdb, 5);
    MI_CpuCopy8(c->f12, s->fe0, 5);
    MI_CpuCopy8(c->f18, s->f60, 0x20);
    MI_CpuCopy8(c->f39, s->key[0], 0xd);
    MI_CpuCopy8(c->f47, s->key[1], 0xd);
    MI_CpuCopy8(c->f55, s->key[2], 0xd);
    MI_CpuCopy8(c->f63, s->key[3], 0xd);
    MI_CpuCopy8(c->f71, s->ssid, 0x20);
    s->mode = 2;
    s->type = 0;
    s->fe7 = 1;
    MI_CpuFill8(s->ff0, 0, 4);
    s->ff5 = 1;
    s->ff6 = 1;
    DWCUtilConfig_Save();
}

#pragma thumb reset
