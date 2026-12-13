#include <nitro/types.h>
#include "w33/darr.h"

#pragma thumb on

extern char data_0210f29c[];
extern char data_0210f2c4[];
extern char data_0210f2fc[];

typedef void (*UnkCb_0209df20)(u32 ip, u16 port, s32 code, s32 flag, void *param);

typedef struct UnkNn_0209df20 {
    void *sock;             /* 0x00 */
    W33Arr *list4;          /* 0x04 */
    W33Arr *list;           /* 0x08 */
    s32 init;               /* 0x0c */
    UnkCb_0209df20 cb10;    /* 0x10 */
    u8 pad14[0x2c - 0x14];
    void *param2c;          /* 0x2c */
    s32 unk30;              /* 0x30 */
} UnkNn_0209df20;

typedef struct UnkEnt_0209df20 {
    u8 pad0[0x20];
    W33Arr *list20;         /* 0x20 */
    u8 pad24[0x2c - 0x24];
    UnkCb_0209df20 cb2c;    /* 0x2c */
    u8 pad30[0x38 - 0x30];
    void *param38;          /* 0x38 */
} UnkEnt_0209df20;

typedef struct UnkKey_0209df20 {
    u32 ip;             /* 0x00 */
    u16 port;           /* 0x04 */
    void *conn;         /* 0x08 */
} UnkKey_0209df20;

UnkNn_0209df20 *func_0209dd6c(void);
void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);
u32 func_020ad750(void *addr);
u16 func_020ad754(void *addr);
char *func_020af190(u32 ip, u16 port, char *buf);
s32 func_0209dd9c(const void *a, const void *b);
void func_0209af3c(W33Arr *a, s32 n);

void func_0209df20(void *addr, u32 reason) {
    char buf[0x18];
    UnkKey_0209df20 key;
    UnkKey_0209df20 key2;
    UnkNn_0209df20 *nn;
    s32 n;
    s32 code;
    s32 idx;
    s32 i;
    s32 flag;
    UnkEnt_0209df20 *ent;

    nn = func_0209dd6c();
    switch (reason) {
    case 7:
        code = 7;
        break;
    case 2:
        code = 2;
        break;
    case 6:
        code = 6;
        break;
    case 0:
        code = 0;
        break;
    default:
        code = 0xd;
        break;
    }
    if (reason == 2) {
        key.ip = func_020ad750(addr);
        key.port = func_020ad754(addr);
        idx = func_0209af80(nn->list4, &key, func_0209dd9c, 0, 0);
        if (idx != -1) {
            func_0209c578(10, 0, 0x10, data_0210f29c, func_020af190(func_020ad750(addr), func_020ad754(addr), buf));
            func_0209af3c(nn->list4, idx);
        }
    }
    n = func_0209ae5c(nn->list);
    for (i = 0; i < n; i++) {
        ent = func_0209ae60(nn->list, i);
        key2.ip = func_020ad750(addr);
        key2.port = func_020ad754(addr);
        idx = func_0209af80(ent->list20, &key2, func_0209dd9c, 0, 0);
        if (idx != -1) {
            if (ent->cb2c != NULL) {
                func_0209c578(10, 0, 0x10, data_0210f2c4);
                flag = 0;
                if (reason == 2) {
                    flag = 1;
                }
                ent->cb2c(func_020ad750(addr), func_020ad754(addr), code, flag, ent->param38);
            }
            func_0209af3c(ent->list20, idx);
            return;
        }
    }
    if (nn->unk30 > 0) {
        if (nn->cb10 != NULL) {
            func_0209c578(10, 0, 0x10, data_0210f2fc);
            flag = 0;
            if (reason == 2) {
                flag = 1;
            }
            nn->cb10(func_020ad750(addr), func_020ad754(addr), code, flag, nn->param2c);
        }
        nn->unk30--;
    }
}

#pragma thumb reset
