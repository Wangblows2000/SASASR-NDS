#include <nitro/types.h>
#include <w29/wm360.h>

#pragma thumb on

void func_02088810(void);
BOOL func_02088708(void);
void func_020d86f4(u16 *msg);

void func_020887cc(u16 *msg) {
    if (msg[1] == 0 && data_02120360->f1e5c == 0 && msg[0] == 0x26) {
        switch (msg[4]) {
        case 5:
            func_02088810();
            func_02088708();
            break;
        case 4:
            func_02088708();
            break;
        default:
            func_020d86f4(msg);
            break;
        }
    }
}

#pragma thumb reset
