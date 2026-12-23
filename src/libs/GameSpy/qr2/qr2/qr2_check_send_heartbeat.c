#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 sock;
    u8 pad04[0x98];
    void (*f9c)(s32, const char *, void *);
    u8 pada0[0xc];
    u32 fac;
    u32 fb0;
    s32 fb4;
    s32 fb8;
    u8 padbc[0x50];
    void *f10c;
} UnkStruct_020b0a9c;

extern char data_02112a5c[];
extern char data_02112a70[];
extern char data_02112ab0[];

u32 current_time(void);
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);
void send_heartbeat(UnkStruct_020b0a9c *c, s32 mode);
void send_keepalive(UnkStruct_020b0a9c *c);

void qr2_check_send_heartbeat(UnkStruct_020b0a9c *c) {
    u32 now = current_time();

    if (c->sock == -1) {
        gsDebugFormat(3, 0, 2, data_02112a5c);
        return;
    }
    if (c->fb8 > 0 && now - c->fac > 10000) {
        if (c->fb8 >= 4) {
            gsDebugFormat(3, 0, 1, data_02112a70);
            c->fb8 = 0;
            c->f9c(5, data_02112ab0, c->f10c);
            return;
        }
        send_heartbeat(c, 3);
        c->fb8++;
    } else if (c->fb4 != 0 && now - c->fac > 10000) {
        send_heartbeat(c, 1);
    } else if (now - c->fac > 60000 || c->fac == 0 || now < c->fac) {
        send_heartbeat(c, 0);
    }
    if (current_time() - c->fb0 > 20000) {
        send_keepalive(c);
    }
}

#pragma thumb reset
