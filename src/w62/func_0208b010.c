#include <nitro/types.h>
#include <w62/wm380.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
} UnkMsg_0208b010;

extern u8 data_0210e7f4[];
extern u8 data_0210e7d4[];

BOOL func_0208b0e0(void);
s32 func_020df3dc(void *p, s32 a, s32 b, s32 c, s32 d);

void func_0208b010(UnkMsg_0208b010 *msg) {
    s32 r;

    if (msg->f2 != 0) {
        func_0208ad94(msg->f2);
        func_0208ad44(9);
        return;
    }
    switch (msg->f4) {
    case 10:
        if (data_02120380.f4->f44 == 2) {
            if (data_02120380.f4->f40 == 4) {
                if (!func_0208b0e0()) {
                    if (data_02120380.log) {
                        data_02120380.log(0x08000000, data_0210e7f4);
                    }
                    func_0208ad44(9);
                }
                return;
            }
            if (data_02120380.f4->f40 == 6) {
                return;
            }
        } else if (data_02120380.f4->f44 == 4) {
            r = func_020df3dc((u8 *)data_02120380.f4 + 0x13e0, 0xd, 7, 0x44, 1);
            if (r) {
                func_0208ad94(r);
                func_0208ad44(9);
                return;
            }
            func_0208ad44(5);
            return;
        }
        func_0208ad44(4);
        return;
    case 11:
        break;
    case 12:
    case 13:
    default:
        if (data_02120380.log) {
            data_02120380.log(0x08000000, data_0210e7d4, msg->f4);
        }
        break;
    }
}

#pragma thumb reset
