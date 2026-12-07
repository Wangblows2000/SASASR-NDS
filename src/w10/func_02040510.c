#include <nitro/types.h>

#pragma thumb on

void func_020d86f4(void);
s32 func_02043668(void *, void *, int);
void func_020436c4(void *, void *);

s32 func_02040510(void **p, void *b, void *c) {
    if (p == NULL) {
        func_020d86f4();
    }
    if (c == NULL) {
        return func_02043668(*p, b, 0x46);
    }
    func_020436c4(*p, c);
    return 0;
}

#pragma thumb reset
