#include <nitro/types.h>
#include "w187/sndcmd.h"

BOOL func_020d9610(u32 tag);
void func_020d9700(void);

#pragma thumb on
void func_020d95ac(u32 tag) {
    if (func_020d9610(tag)) {
        return;
    }
    while (func_020d937c(0) != NULL) {
    }
    if (func_020d9610(tag)) {
        return;
    }
    func_020d9700();
    if (func_020d9610(tag)) {
        return;
    }
    do {
        func_020d937c(1);
    } while (!func_020d9610(tag));
}
#pragma thumb reset
