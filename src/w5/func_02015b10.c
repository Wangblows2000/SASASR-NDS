#include <nitro/types.h>
typedef struct {
    s32 result;
    u8 pad4[0x1410 - 4];
    u8 flag;
    u8 pad1411[3];
    u32 arg;
} UnkStruct_02015b10;
extern void *data_021145d4;
BOOL func_020060c0(void *p);
BOOL func_0200610c(void *p);
BOOL func_0200640c(void *p);
int func_02006620(void *p, u32 a);
BOOL func_02006724(void *p, u32 a);
BOOL func_020067c8(void *p);

#pragma thumb on
BOOL func_02015b10(UnkStruct_02015b10 *p) {
    s32 r = 0;
    int err;
    if (!func_020060c0(data_021145d4) || !func_0200610c(data_021145d4)) {
        r = -1;
    }
    if (r >= 0) {
        if (!func_0200640c(data_021145d4)) {
            r = -4;
        } else {
            err = func_02006620(data_021145d4, p->arg);
            if (err == 0 && p->flag == 0 && func_02006724(data_021145d4, p->arg)) {
                while (func_020067c8(data_021145d4)) {}
            }
            if (err != 0) r = -3;
        }
    }
    p->result = r;
    return r >= 0;
}
#pragma thumb reset
