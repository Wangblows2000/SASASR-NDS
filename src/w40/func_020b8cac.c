#include <nitro/types.h>

typedef struct {
    u8 pad[0xae];
    s8 blocking;
} UnkStruct_Sock;

#pragma thumb on

s32 func_020b8cac(UnkStruct_Sock *s, s32 cmd, s32 arg) {
    if (s == NULL) {
        return -1;
    }
    switch (cmd) {
    case 3:
        if (s->blocking == 1) {
            return 0;
        }
        return 4;
    case 4:
        if (arg & 4) {
            s->blocking = 0;
        } else {
            s->blocking = 1;
        }
        break;
    }
    return 0;
}

#pragma thumb reset
