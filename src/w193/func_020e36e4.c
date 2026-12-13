#include <nitro/types.h>
#include <w193/lock.h>

#pragma thumb on

typedef void (*SigFn_020e36e4)(int sig);
extern SigFn_020e36e4 data_0212ce2c[];
extern void func_020e065c(int code);

int func_020e36e4(int sig) {
    SigFn_020e36e4 h;

    if (sig < 1 || sig > 7) {
        return -1;
    }
    W193_Begin(7);
    h = data_0212ce2c[sig - 1];
    if (h != (SigFn_020e36e4)1) {
        data_0212ce2c[sig - 1] = 0;
    }
    W193_End(7);
    if (h == (SigFn_020e36e4)1 || (h == 0 && sig == 1)) {
        return 0;
    }
    if (h == 0) {
        func_020e065c(0);
    }
    h(sig);
    return 0;
}

#pragma thumb reset
