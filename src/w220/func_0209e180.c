#include <nitro/types.h>
#include "w34/nn.h"

#pragma thumb on

extern char data_0210f390[];
extern char data_0210f34c[];
extern char data_0210f374[];

typedef struct {
    char c[16];
} UnkName_0209e180;

typedef struct {
    u8 pad0[0x10];
    UnkName_0209e180 name;
    u8 pad20[0x3c - 0x20];
} UnkKey_0209e180;

typedef void (*UnkCb_0209e180)(u32 ip, u16 port, const u8 *data, s32 len, void *param, void *param2);

typedef struct UnkEnt_0209e180 {
    u8 pad0[0x28];
    UnkCb_0209e180 cb28; /* 0x28 */
    u8 pad2C[0x38 - 0x2c];
    void *param38;       /* 0x38 */
} UnkEnt_0209e180;

void *__memcpy(void *, const void *, unsigned long);
s32 func_0209dd8c(const void *a, const void *b);

void func_0209e180(void *conn, const u8 *data, s32 len, void *param) {
    W34Nn *nn = func_0209dd6c();
    UnkKey_0209e180 key;
    char buf[24];
    s32 idx;
    UnkEnt_0209e180 *e;
    func_0209c578(10, 0, 0x10, data_0210f390, func_020af190(func_020ad750(conn), func_020ad754(conn), buf));
    if (len >= 16) {
        __memcpy(&key.name, data, 16);
        idx = func_0209af80(nn->list, &key, func_0209dd8c, 0, 0);
        if (idx != -1) {
            e = (UnkEnt_0209e180 *)func_0209ae60(nn->list, idx);
            if (e->cb28 != NULL) {
                func_0209c578(10, 0, 0x10, data_0210f34c);
                data += 16;
                len -= 16;
                e->cb28(func_020ad750(conn), func_020ad754(conn), data, len, param, e->param38);
                return;
            }
        }
    }
    if (nn->cb1c != NULL) {
        func_0209c578(10, 0, 0x10, data_0210f374);
        ((UnkCb_0209e180)nn->cb1c)(func_020ad750(conn), func_020ad754(conn), data, len, param, nn->param2c);
    }
}

#pragma thumb reset
