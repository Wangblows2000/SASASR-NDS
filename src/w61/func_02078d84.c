// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x2c];
    u32 f2c;
    u8 pad30[0x14];
    u8 *f44;
    u8 *f48;
    u8 pad4c[0x14];
    u32 f60;
} UnkStruct_0211ecf0;

extern UnkStruct_0211ecf0 data_0211ecf0;
extern u8 data_0211f1a8[];
extern u8 data_020fe0ec[];
extern u8 data_0211f1e0[];
extern u8 data_020fe0f4[];

u32 func_020d83fc(void);
void func_020d8410(u32 e);
void func_020d5174(void *dst, s32 v, u32 n);
s32 func_020b50a8(u8 *a, u8 *b, u32 c);
BOOL func_02078cd8(void);

BOOL func_02078d84(u8 *bssid, u8 *ssid, s32 len, u32 d) {
    u32 e;
    s32 i;
    e = func_020d83fc();
    data_0211ecf0.f60 = d;
    data_0211ecf0.f44 = data_0211f1a8;
    if (bssid != NULL) {
        for (i = 0; i < 6; i++) {
            data_0211f1a8[i] = *bssid++;
        }
    } else {
        func_020d5174(data_0211f1a8, 0xff, 6);
        data_0211ecf0.f44 = data_020fe0ec;
    }
    data_0211ecf0.f48 = data_0211f1e0;
    if (ssid != NULL && len > 0 && len < 0x20) {
        for (i = 0; i < len; i++) {
            data_0211f1e0[i] = *ssid++;
        }
        for (; i < 0x20; i++) {
            data_0211f1e0[i] = 0;
        }
    } else {
        func_020d5174(data_0211f1e0, 0xff, 0x20);
        data_0211ecf0.f48 = data_020fe0f4;
    }
    if (data_0211ecf0.f2c == 3) {
        if (func_020b50a8(data_0211f1a8, data_0211ecf0.f48, data_0211ecf0.f60) == 3) {
            data_0211ecf0.f2c = 6;
            func_020d8410(e);
            return TRUE;
        }
    } else if (func_02078cd8() == 1) {
        data_0211ecf0.f2c = 6;
        func_020d8410(e);
        return TRUE;
    }
    func_020d8410(e);
    return FALSE;
}

#pragma thumb reset
