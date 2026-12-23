#include <nitro/types.h>

#pragma thumb on

extern char *qr2_registered_key_list[];
extern char data_02113538[];
extern char data_02113550[];
extern char data_0211357c[];
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);

void qr2_register_keyA(s32 idx, char *s) {
    gsDebugFormat(3, 4, 0x40, data_02113538);
    if (idx < 50 || idx > 254) {
        gsDebugFormat(3, 4, 2, data_02113550, idx, s);
        return;
    }
    gsDebugFormat(3, 4, 0x10, data_0211357c, idx, s);
    qr2_registered_key_list[idx] = s;
}

#pragma thumb reset
