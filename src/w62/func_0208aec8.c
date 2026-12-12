#include <nitro/types.h>
#include <w62/wm380.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 f2;
    u8 pad4[4];
    u16 f8;
    u8 pada[0x10 - 0xa];
    u16 f10;
} UnkMsg_0208aec8;

extern u8 data_0210e77c[];
extern u8 data_0210e7a8[];
extern u8 data_0210e7d4[];

s32 func_020deea4(s32 a, s32 aid);
BOOL func_0208afa8(void);

void func_0208aec8(UnkMsg_0208aec8 *msg) {
    u16 bit = 1 << msg->f10;
    s32 r;

    if (msg->f2 != 0) {
        func_0208ad94(msg->f2);
        func_0208ad44(9);
        return;
    }
    switch (msg->f8) {
    case 7:
        if (data_02120380.log) {
            data_02120380.log(0x08000000, data_0210e77c, msg->f10);
        }
        if (data_02120380.f4->f4c && !data_02120380.f4->f4c(msg)) {
            r = func_020deea4(0, msg->f10);
            if (r != 2) {
                func_0208ad94(r);
                func_0208ad44(9);
            }
            return;
        }
        data_02120380.f4->f52 |= bit;
        break;
    case 9:
        if (data_02120380.log) {
            data_02120380.log(0x08000000, data_0210e7a8, msg->f10);
        }
        data_02120380.f4->f52 &= (u16)~bit;
        break;
    case 0:
        if (!func_0208afa8()) {
            func_0208ad44(9);
        }
        break;
    default:
        if (data_02120380.log) {
            data_02120380.log(0x08000000, data_0210e7d4, msg->f8);
        }
        break;
    case 2:
        break;
    }
}

#pragma thumb reset
