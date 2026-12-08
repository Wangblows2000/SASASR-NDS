#include <nitro/types.h>
#include <w44/sndsys.h>

#pragma thumb on

void func_020d92b0(void);
void func_020dab78(W44Callback *cb);
void func_020dab90(W44Callback *cb);
void func_020c6694(void);
void func_020c70a4(void);
void func_020c6808(void);
void func_020c65cc(void *arg);
void func_020c65f4(void *arg);

void func_020c6554(void) {
    if (data_02126374.initialized == 0) {
        data_02126374.initialized = 1;
        func_020d92b0();
        data_02126374.cb0.func = func_020c65cc;
        data_02126374.cb0.arg = NULL;
        data_02126374.cb1.func = func_020c65f4;
        data_02126374.cb1.arg = NULL;
        func_020dab78(&data_02126374.cb0);
        func_020dab90(&data_02126374.cb1);
        func_020c6694();
        func_020c70a4();
        func_020c6808();
        data_02126374.f0 = -1;
        data_02126374.f4 = 1;
    }
}

#pragma thumb reset
