#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 a;
    u64 b;
    u32 sel;
} UnkStruct_02074c98;

void func_02074c98(UnkStruct_02074c98 *p);
BOOL func_02074d9c(void *p);
u64 func_02074d34(void *p);

BOOL func_02075234(u8 *c) {
    UnkStruct_02074c98 mac;
    if (!func_02074d9c(c + 0x10)) {
        return TRUE;
    }
    func_02074c98(&mac);
    if (!mac.sel) {
        return FALSE;
    }
    if (func_02074d34(c + 0x10) == mac.a) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
