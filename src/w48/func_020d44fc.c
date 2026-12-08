#include <nitro/types.h>
#include <w48/mb.h>

#pragma thumb on

typedef struct {
    u16 id;
    u16 result;
} UnkStruct_020d44fc;

typedef void (*MbCb_w48)(u32 type, void *arg);

void func_020d44fc(u16 id, u16 result) {
    UnkStruct_020d44fc s;
    if (result != 2 && result != 0) {
        s.id = id;
        s.result = result;
        (*(MbCb_w48 *)(data_021295f0.work + 0x51c))(0xff, &s);
    }
}

#pragma thumb reset
