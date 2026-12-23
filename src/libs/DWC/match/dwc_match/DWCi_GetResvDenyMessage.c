#include <nitro/types.h>

#pragma thumb on

extern char data_0210ed68[];
extern char data_0210ed88[];
extern char data_0210eda8[];
extern char data_0210edcc[];
extern char data_0210edec[];
extern char data_0210ee20[];
extern char data_0210ee64[];
extern char data_0210ee90[];
extern char data_0210eec4[];
extern char data_0210eee0[];

const char *DWCi_GetResvDenyMessage(s32 code) {
    switch (code) {
    case 0x10:
        return data_0210ed68;
    case 0x11:
        return data_0210ed88;
    case 0x12:
        return data_0210eda8;
    case 0x13:
        return data_0210edcc;
    case 0x14:
        return data_0210edec;
    case 0x15:
        return data_0210ee20;
    case 0x16:
        return data_0210ee64;
    case 0x17:
        return data_0210ee90;
    case 0x18:
        return data_0210eec4;
    default:
        return data_0210eee0;
    }
}

#pragma thumb reset
