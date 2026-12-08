#include <nitro/types.h>
#include <w47/wmwork.h>

#pragma thumb on

void *func_020d12ac(u32 idx) {
    s32 e = func_020d83fc();
    if (data_02129600 != NULL && func_020d1f88(idx)) {
        func_020d5208(data_02129600 + 0x1340 + (idx - 1) * 0x16, data_02129600 + 0x1772, 0x16);
        func_020d8410(e);
        return data_02129600 + 0x1772;
    }
    func_020d8410(e);
    return NULL;
}

#pragma thumb reset
