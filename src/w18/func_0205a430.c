#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x94];
    s8 f94;
} UnkStruct_0205a430;

extern BOOL func_02058aac(UnkStruct_0205a430 *p);
extern void func_020d90d8(u32 a, u32 b, u32 c, u32 d);
extern void func_020d94a4(u32 a);

BOOL func_0205a430(UnkStruct_0205a430 *p) {
    BOOL r = func_02058aac(p);
    if (r != 0) {
        return r;
    }
    func_020d90d8(1 << p->f94, 0, 0, 0);
    func_020d94a4(0);
    return FALSE;
}

#pragma thumb reset
