#include <nitro/types.h>
#include <w32/tab61c.h>

#pragma thumb on

void qr2_keybuffer_add(void *p, u8 id);

void DWCi_QR2KeyListCallback(s32 type, void *p) {
    s32 i;
    switch (type) {
    case 0:
        qr2_keybuffer_add(p, 8);
        qr2_keybuffer_add(p, 10);
        qr2_keybuffer_add(p, 0x32);
        qr2_keybuffer_add(p, 0x33);
        qr2_keybuffer_add(p, 0x34);
        qr2_keybuffer_add(p, 0x35);
        qr2_keybuffer_add(p, 0x36);
        qr2_keybuffer_add(p, 0x37);
        qr2_keybuffer_add(p, 0x38);
        for (i = 0; i < 0x9a; i++) {
            if (sGameMatchKeys_dwc_match[i].unk0 != 0) {
                qr2_keybuffer_add(p, sGameMatchKeys_dwc_match[i].unk0);
            }
        }
        break;
    case 1:
        break;
    case 2:
        break;
    }
}

#pragma thumb reset
