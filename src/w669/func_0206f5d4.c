#include <nitro/types.h>
#include <w23/conn_0211bf70.h>

#pragma thumb on
#pragma opt_propagation off

void func_0206f518(void);
void func_02075758(s32 kind, s32 code);
s32 func_0206eec0(void);
s32 func_020bca74(void);
void func_0206f72c(void);
void func_0206f3d8(W23Conn *p, s32 a, s32 b, s32 c);
s32 func_0206f414(u32 code);
s32 func_0206fe04(u8 *p);

s32 func_0206f5d4(void) {
    W23Conn *c = data_0211bf70.conn;
    s32 r;
    s32 ret;

    if (c == NULL) {
        return 0;
    }
    switch (c->step) {
    case 0:
        break;
    case 1:
        return 2;
    case 2:
        return 2;
    case 3:
        func_0206f518();
        func_02075758(5, data_0211bf70.unk0);
        data_0211bf70.conn->phase = 7;
        data_0211bf70.conn->step = 4;
        return 7;
    case 4:
        return 7;
    case 5:
        return 5;
    }
    ret = c->phase;
    if (ret != 1) {
        r = func_0206eec0();
        if (r == 5) {
            data_0211bf70.conn->phase = 4;
            data_0211bf70.conn->pending = 1;
            data_0211bf70.conn->busy = 1;
            return 4;
        }
        if (r < 0) {
            if (r >= -10) {
                data_0211bf70.conn->busy = 1;
                func_02075758(9, -50199);
                data_0211bf70.conn->phase = 8;
                return 8;
            }
            if (r == -50599 || r == -50699) {
                data_0211bf70.conn->busy = 1;
                func_02075758(5, r);
                data_0211bf70.conn->phase = 7;
                return 7;
            }
            c = data_0211bf70.conn;
            if (c->busy == 0) {
                s32 b;
                s32 a;
                u8 p10;
                u32 pc;
                a = c->param8;
                b = func_020bca74();
                p10 = data_0211bf70.conn->param10;
                pc = data_0211bf70.conn->paramc;
                data_0211bf70.unk0 = r;
                func_0206f72c();
                func_0206f3d8(c, a, 1, (u16)b);
                data_0211bf70.conn->param10 = p10;
                if (pc != 0) {
                    func_0206f414(pc);
                }
                func_0206fe04(data_0211bf70.conn->name);
                data_0211bf70.conn->step = 1;
                ret = 2;
                data_0211bf70.conn->result = 0;
                return ret;
            }
            if ((s32)data_0211bf70.unk0 < r) {
                r = data_0211bf70.unk0;
            }
            func_02075758(5, r);
            data_0211bf70.conn->phase = 7;
            return 7;
        }
        ret = 2;
    }
    return ret;
}

#pragma thumb reset
