#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 pad1[3];
    s32 f4;
    u8 pad8[0xc];
    s32 f14;
    u32 f18;
} UnkStruct_02117614;

extern UnkStruct_02117614 sNetStatus;

void NetStatus_SetError(s32 id, s32 mode) {
    sNetStatus.f14 = id;
    sNetStatus.f4 = mode;
    if (id < 0) {
        id = -id;
        sNetStatus.f14 = id;
    }
    sNetStatus.f0 = 0;
    if (id == 20108) {
        sNetStatus.f18 = 0x16baae11;
        return;
    }
    if (id == 20110) {
        sNetStatus.f18 = 0xa0d19084;
        return;
    }
    if (id == 20101 || (id >= 23000 && id <= 23999)) {
        sNetStatus.f18 = 0x6193345f;
        return;
    }
    if (id == 51103) {
        sNetStatus.f18 = 0xc5d99e50;
        return;
    }
    if (id == 80430) {
        sNetStatus.f18 = 0xf15c697a;
        sNetStatus.f0 = 1;
        return;
    }
    if (id == 80431) {
        sNetStatus.f18 = 0xab0ce58c;
        sNetStatus.f0 = 1;
        return;
    }
    if (id == 80432) {
        sNetStatus.f18 = 0xdab451ac;
        sNetStatus.f0 = 1;
        return;
    }
    if ((id >= 52000 && id <= 52003) || (id >= 52010 && id <= 52012) ||
        (id >= 52100 && id <= 52103) || (id >= 52110 && id <= 52112) ||
        (id >= 52200 && id <= 52203) || (id >= 52210 && id <= 52212) ||
        (id >= 52400 && id <= 52403) || (id >= 52410 && id <= 52412) ||
        (id >= 52500 && id <= 52503) || (id >= 52510 && id <= 52512) ||
        (id >= 52700 && id <= 52703) || (id >= 52710 && id <= 52712)) {
        sNetStatus.f18 = 0xea344d7f;
        return;
    }
    if ((id >= 20000 && id <= 20999) || (id >= 52000 && id <= 52099) ||
        (id >= 52100 && id <= 52199) || (id >= 52200 && id <= 52299) ||
        (id >= 52300 && id <= 52399) || (id >= 53000 && id <= 53099) ||
        (id >= 53100 && id <= 53199) || (id >= 53200 && id <= 53299)) {
        sNetStatus.f18 = 0xa8a916ba;
        return;
    }
    if (id >= 51200 && id <= 51299) {
        sNetStatus.f18 = 0x679b8de6;
        return;
    }
    if (id >= 50000 && id <= 50099) {
        sNetStatus.f18 = 0x07e69a6a;
        return;
    }
    if ((id >= 51000 && id <= 51099) || (id >= 51100 && id <= 51199) || (id >= 51300 && id <= 51399)) {
        sNetStatus.f18 = 0xb1197d8f;
        return;
    }
    if ((id >= 24000 && id <= 24999) || (id >= 25000 && id <= 25999) ||
        (id >= 31000 && id <= 31999) || (id >= 54000 && id <= 54999) ||
        (id >= 60000 && id <= 99999)) {
        sNetStatus.f0 = 1;
        if (mode == 7) {
            sNetStatus.f18 = 0x22cd4192;
            sNetStatus.f0 = 0;
            return;
        }
        if (id >= 31000 && id <= 31999) {
            sNetStatus.f18 = 0x051c4ff2;
            return;
        }
        sNetStatus.f18 = 0x9c0be560;
        return;
    }
    sNetStatus.f18 = 0x9c0be560;
}

#pragma thumb reset
