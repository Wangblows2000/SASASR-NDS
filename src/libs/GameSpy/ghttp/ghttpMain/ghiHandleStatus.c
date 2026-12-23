#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x3c];
    s32 err;            /* 0x3c */
    u8 pad40[0x114 - 0x40];
    s32 status;         /* 0x114 */
} UnkConn_020a0bec;

void ghiHandleStatus(UnkConn_020a0bec *c) {
    s32 code = c->status;
    switch (code / 100) {
    case 1:
    case 2:
    case 3:
        return;
    case 4:
        switch (code) {
        case 401:
            c->err = 9;
            return;
        case 403:
            c->err = 10;
            return;
        case 404:
        case 410:
            c->err = 11;
            return;
        case 402:
        case 405:
        case 406:
        case 407:
        case 408:
        case 409:
        default:
            c->err = 8;
            return;
        }
    case 5:
        c->err = 12;
        break;
    }
}

#pragma thumb reset
