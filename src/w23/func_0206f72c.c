#include <nitro/types.h>
#include <w23/conn_0211bf70.h>

#pragma thumb on

void func_02070038(void);
s32 func_0206fe40(void);
void func_0207004c(void);
BOOL func_0206ef70(void);
void func_020d6ec8(u32 ms);

void func_0206f72c(void) {
    W23Conn *w = data_0211bf70.conn;
    if (w != NULL) {
        if (w->phase == 1) {
            if (w->step == 1) {
                func_02070038();
                while ((u32)(func_0206fe40() - 2) > 2) {
                }
                func_0207004c();
            }
            data_0211bf70.conn = NULL;
        } else {
            while (!func_0206ef70()) {
                func_020d6ec8(10);
            }
            data_0211bf70.conn = NULL;
        }
    }
}

#pragma thumb reset
