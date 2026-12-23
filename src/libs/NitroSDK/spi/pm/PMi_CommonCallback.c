#include <nitro/types.h>
#include <w188/pm.h>

void PMi_CallCallbackAndUnlock(s32 result);

#pragma thumb on
void PMi_CommonCallback(u32 tag, u32 data, BOOL err) {
    u16 cmd = (u16)((data & 0x7f00) >> 8);
    u16 result = (u16)(data & 0xff);

    if (err) {
        PMi_CallCallbackAndUnlock((cmd == 0x61 || cmd == 0x62) ? 1 : 2);
        return;
    }
    switch (cmd) {
    case 0x61:
        if (sWork_pm.data != NULL) {
            *sWork_pm.data = result;
        }
        result = 0;
        break;
    case 0x60:
        result = 0;
        break;
    case 0x63:
        sWork_pm.flagC = 1;
        break;
    case 0x62:
        break;
    }
    PMi_CallCallbackAndUnlock(result);
}
#pragma thumb reset
