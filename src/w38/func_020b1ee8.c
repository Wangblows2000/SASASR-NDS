#include <nitro/types.h>

#pragma thumb on

extern char *data_02113140[];
extern char data_02113538[];
extern char data_02113550[];
extern char data_0211357c[];
void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);

void func_020b1ee8(s32 idx, char *s) {
    func_0209c578(3, 4, 0x40, data_02113538);
    if (idx < 50 || idx > 254) {
        func_0209c578(3, 4, 2, data_02113550, idx, s);
        return;
    }
    func_0209c578(3, 4, 0x10, data_0211357c, idx, s);
    data_02113140[idx] = s;
}

#pragma thumb reset
