// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u8 *f10;
    u8 *f14;
    u32 f18;
} UnkStruct_0211eca0;

extern UnkStruct_0211eca0 data_0211eca0;
extern u8 data_0211ecc8[];
extern u8 data_020fe0ec[];
extern u8 data_0211ecd0[];
extern u8 data_020fe0f4[];

u32 func_020d83fc(void);
void func_020d8410(u32 e);
void func_020d5174(void *dst, s32 v, u32 n);
s32 func_020b50a8(u8 *a, u8 *b, u32 c);
BOOL func_02078628(void);

BOOL func_020786d4(u8 *bssid, u8 *ssid, s32 len, u32 d) {
    u32 e;
    s32 i;
    e = func_020d83fc();
    data_0211eca0.f4 = d;
    if (bssid != NULL) {
        for (i = 0; i < 6; i++) {
            data_0211ecc8[i] = *bssid++;
        }
        data_0211eca0.f10 = data_0211ecc8;
    } else {
        func_020d5174(data_0211ecc8, 0xff, 6);
        data_0211eca0.f10 = data_020fe0ec;
    }
    if (ssid != NULL && len > 0 && len <= 0x20) {
        for (i = 0; i < len; i++) {
            data_0211ecd0[i] = *ssid++;
        }
        for (; i < 0x20; i++) {
            data_0211ecd0[i] = 0;
        }
        data_0211eca0.f14 = data_0211ecd0;
    } else {
        func_020d5174(data_0211ecd0, 0xff, 0x20);
        data_0211eca0.f14 = data_020fe0f4;
    }
    if (data_0211eca0.f18 == 3) {
        if (func_020b50a8(data_0211eca0.f10, data_0211eca0.f14, data_0211eca0.f4) == 3) {
            data_0211eca0.f18 = 6;
            func_020d8410(e);
            return TRUE;
        }
    } else if (func_02078628() == 1) {
        data_0211eca0.f18 = 6;
        func_020d8410(e);
        return TRUE;
    }
    func_020d8410(e);
    return FALSE;
}

#pragma thumb reset
