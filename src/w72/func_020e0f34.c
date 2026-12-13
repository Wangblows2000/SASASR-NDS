#include <nitro/types.h>

typedef struct UnkStruct_020e0f34 {
    u32 _0;
    u32 _4_0 : 2;
    u32 kind : 3;
    u32 _4_5 : 2;
    u32 mode : 3;
    u32 _4_10 : 22;
    u32 state : 3;
    u32 _8_3 : 29;
    u8 _c;
    u8 _d;
    u8 _e[0x18 - 0xe];
    u32 _18;
    u32 _1c;
    u32 _20;
    u32 _24;
    u32 _28;
    u8 _2c[0x34 - 0x2c];
    u32 _34;
    BOOL (*cb)(u32, u32 *, s32, u32);
    u8 _3c[0x48 - 0x3c];
    u32 _48;
} UnkStruct_020e0f34;

extern u32 data_0212ce24;
extern BOOL func_020e0838(UnkStruct_020e0f34 *o, u32 x);
extern u32 func_020e0e34(UnkStruct_020e0f34 *o);

#pragma thumb on
s32 func_020e0f34(UnkStruct_020e0f34 *o, u32 pos, s32 whence, ...) {
    if ((u8)o->mode != 1 || o->_d != 0) {
        data_0212ce24 = 0x28;
        return -1;
    }
    if (o->state == 1 && func_020e0838(o, 0)) {
        o->_d = 1;
        o->_28 = 0;
        data_0212ce24 = 0x28;
        return -1;
    }
    if (whence == 1) {
        whence = 0;
        pos += func_020e0e34(o);
    }
    if (whence != 2 && o->kind != 3 && (o->state == 2 || o->state == 3)) {
        if (pos >= o->_18 || pos < o->_34) {
            o->state = 0;
        } else {
            o->_24 = o->_1c + (pos - o->_34);
            o->_28 = o->_18 - pos;
            o->state = 2;
        }
    } else {
        o->state = 0;
    }
    if (o->state == 0) {
        if (o->cb != NULL && o->cb(o->_0, &pos, whence, o->_48)) {
            o->_d = 1;
            o->_28 = 0;
            data_0212ce24 = 0x28;
            return -1;
        }
        o->_c = 0;
        o->_18 = pos;
        o->_28 = 0;
    }
    return 0;
}
#pragma thumb reset
