#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x5e0];
    void *unk5E0;
} UnkStruct_020996c0;

BOOL func_02075744(void);
UnkStruct_020996c0 *func_020996c0(void);
void *func_020b3264(void *a, s32 b);
s32 func_020b28fc(void *p, s32 b, s32 c);

s32 func_02092508(s32 a, s32 b, s32 c) {
    void *p;
    if (func_020996c0() == NULL || func_02075744()) {
        return c;
    }
    p = func_020b3264(func_020996c0()->unk5E0, a);
    if (p != NULL) {
        c = func_020b28fc(p, b, c);
    }
    return c;
}

#pragma thumb reset
