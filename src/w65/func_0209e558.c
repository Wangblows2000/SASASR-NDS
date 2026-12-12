#include <nitro/types.h>
#include "w33/darr.h"

#pragma thumb on

extern char data_0210f4fc[];
extern char data_0210f524[];
extern char data_0210f558[];

typedef struct UnkStruct_0209e558 {
    void *sock;         /* 0x00 */
    W33Arr *list4;      /* 0x04 */
    W33Arr *list;       /* 0x08 */
    s32 init;           /* 0x0c */
    u8 pad10[0x30 - 0x10];
    s32 unk30;          /* 0x30 */
} UnkStruct_0209e558;

typedef struct UnkConn_0209e558 {
    u32 ip;             /* 0x00 */
    u16 port;           /* 0x04 */
    void *conn;         /* 0x08 */
} UnkConn_0209e558;

typedef struct {
    char c[16];
} UnkName_0209e558;

typedef struct UnkKey_0209e558 {
    UnkName_0209e558 name;  /* 0x00 */
    u8 pad10[0x3c - 0x10];
} UnkKey_0209e558;

typedef struct UnkEnt_0209e558 {
    u8 pad0[0x20];
    W33Arr *list20;     /* 0x20 */
} UnkEnt_0209e558;

typedef struct UnkCbs_0209e558 {
    void *cb0;
    void *cb4;
    void *cb8;
    void *cbC;
} UnkCbs_0209e558;

UnkStruct_0209e558 *func_0209dd6c(void);
void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);
char *func_020af190(u32 ip, u16 port, char *buf);
s32 func_020ad734(void *p);
void func_0209ae78(W33Arr *a, const void *elem);
void func_020ad554(void *sock, void **out, char *addr, const char *name, s32 len, void *arg, UnkCbs_0209e558 *cbs, s32 unk);
s32 func_0209dd9c(const void *a, const void *b);
s32 func_0209dd80(const void *a, const void *b);
void func_0209de1c(void *conn, s32 reason);
void func_0209df20(void);
void func_0209e0c0(void);
void func_0209e180(void *conn, const u8 *data, s32 len, void *param);

s32 func_0209e558(u32 ip, u16 port, const char *name, void *arg) {
    UnkStruct_0209e558 *nn = func_0209dd6c();
    char buf[24];
    UnkConn_0209e558 c;
    UnkKey_0209e558 key;
    UnkCbs_0209e558 cbs;
    void *last;
    s32 idx;
    s32 st;
    UnkConn_0209e558 *e4;
    if (nn->init == 0) {
        func_0209c578(10, 0, 0xf, data_0210f4fc);
        return 3;
    }
    if (ip == 0 || port == 0) {
        func_0209c578(10, 0, 0xf, data_0210f524);
        return 10;
    }
    c.port = port;
    c.ip = ip;
    idx = func_0209af80(nn->list4, &c, func_0209dd9c, 0, 0);
    if (idx != -1) {
        e4 = (UnkConn_0209e558 *)func_0209ae60(nn->list4, idx);
        st = func_020ad734(e4->conn);
        if (st == 1) {
            func_0209c578(10, 0, 0xf, data_0210f558);
            return 5;
        }
        if (st == 0) {
            key.name = *(const UnkName_0209e558 *)name;
            idx = func_0209af80(nn->list, &key, func_0209dd80, 0, 0);
            if (idx != -1) {
                func_0209ae78(((UnkEnt_0209e558 *)func_0209ae60(nn->list, idx))->list20, e4);
            }
        }
    } else {
        func_020af190(ip, port, buf);
        cbs.cb8 = (void *)func_0209de1c;
        cbs.cb0 = (void *)func_0209df20;
        cbs.cbC = (void *)func_0209e0c0;
        cbs.cb4 = (void *)func_0209e180;
        func_020ad554(nn->sock, &c.conn, buf, name, 16, arg, &cbs, 0);
        func_0209ae78(nn->list4, &c);
        key.name = *(const UnkName_0209e558 *)name;
        idx = func_0209af80(nn->list, &key, func_0209dd80, 0, 0);
        if (idx != -1) {
            last = func_0209ae60(nn->list4, func_0209ae5c(nn->list4) - 1);
            func_0209ae78(((UnkEnt_0209e558 *)func_0209ae60(nn->list, idx))->list20, &last);
        } else {
            nn->unk30++;
        }
    }
    return 0;
}

#pragma thumb reset
