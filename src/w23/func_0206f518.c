#include <nitro/types.h>
#include <w23/conn_0211bf70.h>

#pragma thumb on

s32 func_0206fe40(void);
void func_0207004c(void);
void func_0206f4a4(const u8 *name, void *b, s32 c, s32 d, const void *key, s32 mode);
void func_0206f094(void);
s32 func_0206ee24(void);
s32 func_020b53b4(void);

void func_0206f518(void) {
    W23Conn *w = data_0211bf70.conn;
    if (w == NULL) {
        return;
    }
    switch (w->step) {
    case 1:
        w->result = 0;
        data_0211bf70.conn->step = func_0206fe40();
        return;
    case 2:
        func_0207004c();
        w = data_0211bf70.conn;
        func_0206f4a4(w->name, w->key, w->arg58, w->arg5c, w->arg5e, 8);
        func_0206f094();
        data_0211bf70.conn->step = 0;
        return;
    case 3:
        func_0207004c();
        data_0211bf70.conn->result = -1;
        data_0211bf70.conn->busy = 1;
        return;
    case 4:
    case 5:
        return;
    }
    if (w->phase == 2) {
        data_0211bf70.conn->result = func_0206ee24();
    } else if (w->phase == 4 && w->pending != 0 && func_020b53b4() != 9) {
        data_0211bf70.conn->pending = 0;
        data_0211bf70.conn->phase = 6;
    }
}

#pragma thumb reset
