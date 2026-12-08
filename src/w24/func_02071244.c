#include <nitro/types.h>
#include <w24/mod.h>

#pragma thumb on

void func_020d72bc(void *p);
void func_020d72f8(void *p);
BOOL func_020d6d1c(void *p);
void func_020d6cf4(void *p);
void func_0207224c(void);

void func_02071244(void) {
    if (W24_CTX == 0) {
        return;
    }
    func_020d72bc(W24_CTX + 0x13d8);
    W24_U32(W24_CTX, 0x13f0) = 1;
    func_020d72f8(W24_CTX + 0x13d8);
    if (W24_U32(W24_CTX, 0x1314) != 0) {
        func_0207224c();
    }
    if (W24_U32(W24_CTX, 0x1384) != 0 && !func_020d6d1c(W24_CTX + 0x1318)) {
        func_020d6cf4(W24_CTX + 0x1318);
    }
}

#pragma thumb reset
