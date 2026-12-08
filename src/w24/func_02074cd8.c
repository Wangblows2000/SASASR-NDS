#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 f0;
    u64 f8;
    u16 f10;
    u16 f12;
} UnkStruct_02073dec;

void func_02073dec(UnkStruct_02073dec *p);

BOOL func_02074cd8(void) {
    UnkStruct_02073dec cur;
    func_02073dec(&cur);
    if (cur.f8 == 0 && cur.f0 == 0) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
