#include <nitro/types.h>

#pragma thumb on

extern char data_02110de0[];

typedef struct Conn_020a94dc {
    s32 state;
    u8 pad4[0xc];
    u32 id;
    s32 timeout;
    u8 pad18[0x4c - 0x18];
    struct Conn_020a94dc *next;
} Conn_020a94dc;

void func_0209e7d0(void);
int func_020a93d8(void *p, Conn_020a94dc *c);
s32 func_0209c0c0(u32 *out);
void func_0209c578(int a, int b, int c, const char *fmt, ...);
void func_020a944c(void *p, Conn_020a94dc *c);

/* Processes every connection and frees the closed, failed and timed-out ones. */
int func_020a94dc(u8 **p) {
    u8 *o = *p;
    Conn_020a94dc *c;
    Conn_020a94dc *next;
    func_0209e7d0();
    for (c = *(Conn_020a94dc **)(o + 0x5d4); c != 0; c = next) {
        next = c->next;
        if (c->state == 0x6a) {
            func_0209c578(1, 4, 8, data_02110de0, c->id);
            func_020a944c(p, c);
        } else {
            int r = func_020a93d8(p, c);
            if (c->state == 0x6a || r != 0 || func_0209c0c0(NULL) > c->timeout) {
                func_0209c578(1, 4, 8, data_02110de0, c->id);
                func_020a944c(p, c);
            }
        }
    }
    return 0;
}

#pragma thumb reset
