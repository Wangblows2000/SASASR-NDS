#include <nitro/types.h>
#include <w62/wcfg.h>

#pragma thumb on

typedef struct {
    u8 ssid[0x20];
    s32 f20;
    u8 pad24[4];
    u8 key[4][0x20];
} UnkCfg_02088dc0;

void DWCUtilConfig_ImportRakuRaku(const UnkCfg_02088dc0 *c) {
    W62WifiSet *s = &sWork_util_config->s;
    s32 len = 0;
    s32 i;

    MI_CpuFill8(s->f0, 0, 0xef);
    MI_CpuCopy8(c->ssid, s->ssid, 0x20);
    switch (c->f20) {
    case 1:
        s->mode = 1;
        len = 5;
        break;
    case 2:
        s->mode = 2;
        len = 0xd;
        break;
    case 3:
        s->mode = 3;
        len = 0x10;
        break;
    default:
        s->mode = 0;
        break;
    }
    s->type = 0;
    for (i = 0; i < 4; i++) {
        MI_CpuCopy8(c->key[i], s->key[i], len);
    }
    s->fe7 = 2;
    MI_CpuFill8(s->ff0, 0, 4);
    s->ff5 = 1;
    s->ff6 = 1;
    DWCUtilConfig_Save();
}

#pragma thumb reset
