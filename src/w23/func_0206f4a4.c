#include <nitro/types.h>
#include <w23/conn_0211bf70.h>

#pragma thumb on

void func_0206f434(void);
s32 func_0206f5d4(void);
void func_0206efa4(const u8 *name, void *b, s32 c, s32 d, const void *key, s32 mode);

void func_0206f4a4(const u8 *name, void *b, s32 c, s32 d, const void *key, s32 mode) {
    func_0206f434();
    if (data_0211bf70.conn != NULL) {
        data_0211bf70.conn->busy = 1;
    }
    if (func_0206f5d4() == 2) {
        func_0206efa4(name, b, c, d, key, mode);
    }
}

#pragma thumb reset
