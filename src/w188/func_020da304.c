#include <nitro/types.h>
#include <w188/pm.h>

void func_020da270(s32 result);

#pragma thumb on
void func_020da304(u32 tag, u32 data, BOOL err) {
    u16 cmd = (u16)((data & 0x7f00) >> 8);
    u16 result = (u16)(data & 0xff);

    if (err) {
        func_020da270((cmd == 0x61 || cmd == 0x62) ? 1 : 2);
        return;
    }
    switch (cmd) {
    case 0x61:
        if (data_0212b6e0.data != NULL) {
            *data_0212b6e0.data = result;
        }
        result = 0;
        break;
    case 0x60:
        result = 0;
        break;
    case 0x63:
        data_0212b6e0.flagC = 1;
        break;
    case 0x62:
        break;
    }
    func_020da270(result);
}
#pragma thumb reset
