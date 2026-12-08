#include <nitro/types.h>
#include "w34/greq.h"

#pragma thumb on

W34GReq *func_0209f5e0(s32 id) {
    W34GReq *r;
    func_0209efe4();
    if (id < 0 || id >= data_02121010.count) {
        func_0209efe8();
        return 0;
    }
    r = data_02121010.reqs[id];
    if (r->inUse == 0) {
        r = 0;
    }
    func_0209efe8();
    return r;
}

#pragma thumb reset
