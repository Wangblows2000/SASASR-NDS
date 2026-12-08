#include <nitro/types.h>
#include "w34/greq.h"

#pragma thumb on

void func_0209f618(void (*fn)(W34GReq *r));
void func_0209f4e0(W34GReq *r);

void func_0209f75c(void) {
    s32 i;
    if (data_02121010.reqs != 0) {
        func_0209f618(func_0209f4e0);
        for (i = 0; i < data_02121010.count; i++) {
            func_0209c69c(data_02121010.reqs[i]);
        }
        func_0209c69c(data_02121010.reqs);
        data_02121010.reqs = 0;
        data_02121010.count = 0;
        data_02121010.active = 0;
    }
}

#pragma thumb reset
