#include <nitro/types.h>

#pragma thumb on

extern char data_02110cec[];
extern char data_02110dfc[];
void func_020abe88(void *p, const char *msg);
void func_020abe6c(void *p, int code, const char *msg);
void func_020a5dac(void *p, u32 a, s32 type);
void func_0209e4e8(u32 sock, u16 port, s32 *st);
int func_0209e558(u32 sock, u16 port, void *buf, int timeout);

typedef struct {
    u8 pad[0x1c];
    u32 sock;
    u16 port;
} Addr_020a963c;

typedef struct {
    u8 pad[0xc];
    Addr_020a963c *addr;
} Item_020a963c;

typedef struct {
    s32 state;
    u8 pad0[4];
    u32 sock;
    u16 port;
    u8 pad1[2];
    u32 id;
} Conn_020a963c;

BOOL func_020a9d04(void *p, u32 id, Item_020a963c **out);

int func_020a963c(u8 **p, Conn_020a963c *c) {
    u8 *o = *p;
    Item_020a963c *it;
    s32 st;
    if (!func_020a9d04(p, c->id, &it)) {
        func_020abe88(p, data_02110cec);
        return 3;
    }
    if (it->addr != 0) {
        func_0209e4e8(it->addr->sock, it->addr->port, &st);
        if (st != 1 || st != 0) {
            if (func_0209e558(it->addr->sock, it->addr->port, o + 0x220, 10000) != 5) {
                func_020abe6c(p, 5, data_02110dfc);
                func_020a5dac(p, 3, 0);
                return 3;
            }
        }
        c->sock = it->addr->sock;
        c->port = it->addr->port;
    }
    c->state = 0x67;
    return 0;
}

#pragma thumb reset
