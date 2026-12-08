#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 a;
    u64 b;
    u32 sel;
} UnkStruct_02074c98;

void func_02074c98(UnkStruct_02074c98 *p);
u64 func_02074d34(void *o);

BOOL func_02075158(void *o) {
    UnkStruct_02074c98 mac;
    func_02074c98(&mac);
    if (mac.sel) {
        if (func_02074d34(o) == mac.a) {
            return TRUE;
        }
        return FALSE;
    }
    if (func_02074d34(o) == mac.b) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
