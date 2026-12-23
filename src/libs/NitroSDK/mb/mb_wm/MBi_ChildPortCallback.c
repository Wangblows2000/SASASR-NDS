#include <nitro/types.h>
#include <w48/mb.h>

#pragma thumb on

typedef struct {
    u16 h0;
    u16 result;
    u16 state;
} UnkStruct_020d3644;

typedef void (*MbCb_w48)(u32 type, void *arg);

void MBi_ChildPortCallback(UnkStruct_020d3644 *p) {
    if (p->result == 0) {
        switch (p->state) {
        case 7:
            break;
        case 9:
            break;
        case 0x15:
            (*(MbCb_w48 *)(sWork_mb_wm.work + 0x51c))(9, p);
            break;
        case 0x19:
            break;
        case 0x1a:
            break;
        }
    }
}

#pragma thumb reset
