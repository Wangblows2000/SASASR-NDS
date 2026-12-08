#include <nitro/types.h>

#pragma thumb on

extern void *data_021136cc;

void func_02000b64(void *p);
void func_020b8788(void);
void func_020b6dac(void);
int func_020b6d80(void);
void func_020b8490(void);

int func_020b6d44(void *x) {
    int r;
    func_02000b64((void *)0x02000c10);
    if (data_021136cc != 0) {
        return 0;
    }
    func_020b8788();
    data_021136cc = x;
    func_020b6dac();
    r = func_020b6d80();
    if (r < 0) {
        func_020b8490();
        data_021136cc = 0;
    }
    return r;
}

#pragma thumb reset
