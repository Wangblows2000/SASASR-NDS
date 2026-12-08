#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 f0;
    u64 f8;
    u16 f10;
    u16 f12;
} UnkStruct_02074b48;

void func_02073dec(UnkStruct_02074b48 *p);
BOOL func_02073eb8(UnkStruct_02074b48 *info, void *buf);

BOOL func_02074b48(UnkStruct_02074b48 *dst, void *buf) {
    UnkStruct_02074b48 cur;
    func_02073dec(&cur);
    dst->f0 = dst->f8;
    dst->f8 = cur.f8;
    if (func_02073eb8(dst, buf)) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
