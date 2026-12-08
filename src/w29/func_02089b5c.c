#include <nitro/types.h>
#include <w29/wm374.h>

#pragma thumb on

void func_02089ca8(u16 *msg);
void func_02089bb8(u16 *msg);
void func_02089a94(void);
void func_020d86f4(u16 *msg);

void func_02089b5c(u16 *msg) {
    if (msg[1] == 0) {
        if (data_02120374->f1b94 != 0) {
            if (msg[0] == 2) {
                data_02120374->f1b94 = 2;
            }
        } else if (msg[0] == 0x26) {
            switch (msg[4]) {
            case 5:
                if (data_02120374->f1b96 != 0) {
                    func_02089ca8(msg);
                } else {
                    func_02089bb8(msg);
                }
                func_02089a94();
                break;
            case 4:
                func_02089a94();
                break;
            default:
                func_020d86f4(msg);
                break;
            }
        }
    }
}

#pragma thumb reset
