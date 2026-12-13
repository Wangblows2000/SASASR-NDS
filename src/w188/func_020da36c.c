#include <nitro/types.h>
#include <w188/pm.h>

u32 func_020d83fc(void);
void func_020d8410(u32 e);
void func_020da678(u32 word);

#pragma thumb on
s32 func_020da36c(const u32 *words, s32 n, u16 *data, void (*cb)(s32, void *, void *, u32), void *arg) {
    u32 e = func_020d83fc();
    s32 i;

    if (data_0212b6e0.busy) {
        func_020d8410(e);
        return 1;
    }
    data_0212b6e0.busy = 1;
    data_0212b6e0.data = data;
    data_0212b6e0.cb = cb;
    data_0212b6e0.cbArg = arg;
    for (i = 0; i < n; i++) {
        func_020da678(words[i]);
    }
    func_020d8410(e);
    return 0;
}
#pragma thumb reset
