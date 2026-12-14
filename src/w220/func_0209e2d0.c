#include <nitro/types.h>
#include "w34/nn.h"

#pragma thumb on

extern char data_0210f3ec[];
extern char data_0210f418[];
extern char data_0210f45c[];

typedef struct {
    char c[16];
} UnkName_0209e2d0;

typedef struct UnkEnt_0209e2d0 {
    u32 ip;                 /* 0x00 */
    u16 port;               /* 0x04 */
    void *conn;             /* 0x08 */
    UnkName_0209e2d0 name;  /* 0x0c */
    u8 pad1C[0x48 - 0x1c];
} UnkEnt_0209e2d0;

typedef struct UnkCbs_0209e2d0 {
    void *cb0;
    void *cb4;
    void *cb8;
    void *cbC;
} UnkCbs_0209e2d0;

typedef void (*UnkCb_0209e2d0)(u32 ip, u16 port, void *arg, const u8 *data, s32 len, void *param);

void *__memcpy(void *, const void *, unsigned long);
void func_0209ae78(W33Arr *a, const void *elem);
void func_0209af08(W33Arr *a, s32 n);
void func_020ad544(void *conn, UnkCbs_0209e2d0 *cbs);
void func_020ad54c(void *conn, s32 a, s32 b);
s32 func_0209dd80(const void *a, const void *b);
void func_0209de1c(void *conn, s32 reason);
void func_0209df20(void);
void func_0209e0c0(void);
void func_0209e180(void *conn, const u8 *data, s32 len, void *param);

void func_0209e2d0(void *unused, void *conn, u32 ip, u16 port, void *arg, const u8 *data, s32 len) {
    W34Nn *nn = func_0209dd6c();
    UnkEnt_0209e2d0 ent;
    char buf[24];
    UnkCbs_0209e2d0 cbs;
    func_0209c578(10, 0, 0x10, data_0210f3ec, func_020af190(ip, port, buf));
    if (len >= 16) {
        __memcpy(&ent.name, data, sizeof(ent.name));
        ent.ip = ip;
        ent.port = port;
        ent.conn = conn;
        func_0209ae78(nn->list4, &ent);
        if (func_0209af80(nn->list, &ent.name, func_0209dd80, 0, 0) != -1) {
            cbs.cb8 = (void *)func_0209de1c;
            cbs.cb0 = (void *)func_0209df20;
            cbs.cbC = (void *)func_0209e0c0;
            cbs.cb4 = (void *)func_0209e180;
            func_020ad544(ent.conn, &cbs);
            func_0209c578(10, 0, 0x10, data_0210f418);
            return;
        }
    }
    if (nn->cb20 != NULL) {
        func_0209c578(10, 0, 0x10, data_0210f45c, func_020af190(ip, port, buf));
        ((UnkCb_0209e2d0)nn->cb20)(ip, port, arg, data, len, nn->param2c);
        return;
    }
    func_020ad54c(conn, 0, 0);
    func_0209af08(nn->list4, func_0209ae5c(nn->list4) - 1);
}

#pragma thumb reset
