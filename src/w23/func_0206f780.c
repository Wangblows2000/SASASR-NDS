#include <nitro/types.h>
#include <w23/conn_0211bf70.h>

#pragma thumb on

void func_02070038(void);
s32 func_0206fe40(void);
void func_0207004c(void);
BOOL func_0206ef70(void);

BOOL func_0206f780(void) {
    W23Conn *w = data_0211bf70.conn;
    if (w == NULL) {
        return TRUE;
    }
    if (w->phase == 8) {
        return TRUE;
    }
    if (w->phase == 1) {
        if (w->step == 1) {
            func_02070038();
            data_0211bf70.conn->step = 5;
            return FALSE;
        }
        if (w->step == 5) {
            s32 r = func_0206fe40();
            if (r == 1) {
                return FALSE;
            }
            if ((u32)(r - 2) <= 2) {
                func_0207004c();
            }
        }
        data_0211bf70.conn = NULL;
        return TRUE;
    }
    w->phase = 5;
    if (func_0206ef70()) {
        data_0211bf70.conn = NULL;
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
