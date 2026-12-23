#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0xac];
    u32 fac;
    u32 pad_b0;
    u32 fb4;
    u32 pad_b8;
    u32 fbc;
} UnkStruct_020b0b84;

extern UnkStruct_020b0b84 *current_rec;
extern char data_02112ae8[];
extern char data_02112b04[];
extern char data_02112b3c[];
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);
u32 current_time(void);
void send_heartbeat(UnkStruct_020b0b84 *c, s32 a);

void qr2_send_statechanged(UnkStruct_020b0b84 *c) {
    gsDebugFormat(3, 4, 0x40, data_02112ae8);
    if (c == 0) {
        c = current_rec;
    }
    if (c->fbc == 0) {
        gsDebugFormat(3, 4, 4, data_02112b04);
        return;
    }
    if (current_time() - c->fac < 10000) {
        gsDebugFormat(3, 4, 8, data_02112b3c);
        c->fb4 = 1;
    } else {
        send_heartbeat(c, 1);
        c->fb4 = 0;
    }
}

#pragma thumb reset
