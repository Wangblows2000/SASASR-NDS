#include <nitro/types.h>
#include "w97/gpi.h"
#include "w66/conn.h"

#pragma thumb on

typedef struct {
    u8 pad0[0x10c];
    s32 f10c;           /* 0x10c */
    u8 pad110[0x1f0 - 0x110];
    s32 sock;           /* 0x1f0 */
    s32 state;          /* 0x1f4 */
    u8 pad1f8[0x220 - 0x1f8];
    char name[0x10];    /* 0x220 */
    u16 port;           /* 0x230 */
} Conn_020a60c4;

typedef struct {
    u8 pad0[0x14];
    s32 f14;
} Op_020a60c4;

typedef struct {
    u8 pad[0xc];
    u32 **list;
} Host_020a60c4;

extern char data_021104c8[];
extern char data_021104d4[];
extern char data_021104ec[];
extern char data_02110510[];
extern char data_02110544[];
extern char data_0211056c[];
extern char data_021105a4[];
extern char data_021105d0[];
extern char data_021105f8[];
extern char data_02110448[];
extern char data_0211062c[];
extern char data_02110660[];

char *func_020e3818(char *d, const char *s, u32 n);
BOOL func_0209e3d4(void);
s32 func_0209e3e0(u16 port, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j);
u16 func_0209e838(void);
s32 func_0209e85c(char *a, char *b, s32 c, void *d, void *e, void *f, void *g, void *h);
void func_020a9860(void);
void func_020a99f4(void);
void func_020a989c(void);
void func_020a997c(void);
u32 func_0209be34(const char *name);
Host_020a60c4 *func_020b8b48(const char *name);

static inline u16 HtoNs_020a60c4(u16 v) {
    return ((v >> 8) & 0xff) | ((v << 8) & 0xff00);
}

s32 func_020a60c4(Conn_020a60c4 **conn, Op_020a60c4 *op) {
    Conn_020a60c4 *o = *conn;
    u16 port;
    s32 r;
    Host_020a60c4 *h;

    func_020e3818(o->name, data_021104c8, 0x10);
    if (!func_0209e3d4()) {
        port = 6500;
        func_0209c578(1, 0, 8, data_021104d4);
        r = func_0209e3e0(port, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        if (r != 0) {
            while (r != 0 && port < 6600) {
                func_0209c578(1, 0, 0x10, data_021104ec, port);
                port++;
                r = func_0209e3e0(port, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
            if (r != 0) {
                func_0209c578(1, 0, 1, data_02110510);
                func_020abe6c((W97Conn **)conn, 8, data_02110544);
                func_020a5dac((W97Conn **)conn, 3, 1);
                return 3;
            }
        }
        if (o->f10c == 0)
            o->port = port;
    } else {
        func_0209c578(1, 0, 8, data_0211056c);
        o->port = func_0209e838();
    }
    if (func_0209e85c(o->name, o->name, 0, func_020a997c, func_020a9860, func_020a99f4, func_020a989c, conn) != 0) {
        func_020abe6c((W97Conn **)conn, 8, data_021105a4);
        func_020a5dac((W97Conn **)conn, 3, 1);
        return 3;
    }
    if (o->f10c != 0)
        o->port = 0;
    o->sock = func_0209bd00(2, 1, 0);
    if (o->sock == -1) {
        func_020abe6c((W97Conn **)conn, 5, data_021105d0);
        func_020a5dac((W97Conn **)conn, 3, 1);
        return 3;
    }
    if (func_0209bef8(o->sock, 0) == 0) {
        func_020abe6c((W97Conn **)conn, 5, data_021105f8);
        func_020a5dac((W97Conn **)conn, 3, 1);
        return 3;
    }
    {
        W66SockAddrIn addr = {0};
        addr.family = 2;
        if (func_0209be34(data_02110448) == (u32)-1) {
            h = func_020b8b48(data_02110448);
            if (h == NULL) {
                func_020abe6c((W97Conn **)conn, 5, data_0211062c);
                func_020a5dac((W97Conn **)conn, 3, 1);
                return 3;
            }
            addr.addr = *h->list[0];
        } else {
            addr.addr = func_0209be34(data_02110448);
        }
        addr.port = HtoNs_020a60c4(29900);
        if (func_0209bd68(o->sock, &addr, sizeof(addr)) == -1) {
            r = func_0209be4c(o->sock);
            if (r != -6 && r != -26 && r != -76) {
                func_020abe6c((W97Conn **)conn, 5, data_02110660);
                func_020a5dac((W97Conn **)conn, 3, 1);
                return 3;
            }
        }
    }
    op->f14 = 1;
    o->state = 1;
    return 0;
}

#pragma thumb reset
