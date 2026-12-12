#include <nitro/types.h>

typedef struct {
    u8 pad0[0xc];
    u32 *args;
    u8 pad10[4];
    u8 ret[8];
} UnkReq_0204d834;

extern void *data_02114cec;
s32 func_02018660(void *);
s32 func_02018664(void *);
s32 func_02018668(void *);
s32 func_0201866c(void *);
s32 func_02018670(void *);
BOOL func_02018674(void *);
void func_0206c650(void *, s32);
void func_0206c68c(void *, s32);

#pragma thumb on
void func_0204d834(void *self, UnkReq_0204d834 *req) {
    switch (req->args[0]) {
    case 0x49225ffd:
        func_0206c650(req->ret, func_02018660(data_02114cec));
        break;
    case 0x18da9315:
        func_0206c650(req->ret, func_02018668(data_02114cec));
        break;
    case 0x8d20a970:
        func_0206c650(req->ret, func_0201866c(data_02114cec));
        break;
    case 0xecafa01f:
        func_0206c650(req->ret, func_02018664(data_02114cec));
        break;
    case 0x668ad35e:
        if (func_02018674(data_02114cec)) {
            func_0206c650(req->ret, 0);
        } else {
            func_0206c650(req->ret, 1);
        }
        break;
    case 0x132c557f:
        func_0206c68c(req->ret, 0x14);
        break;
    case 0xfd270921:
        func_0206c650(req->ret, func_02018670(data_02114cec));
        break;
    }
}
#pragma thumb reset
