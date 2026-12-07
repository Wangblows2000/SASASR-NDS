#include <nitro/types.h>

typedef struct { u32 a, b; } UnkTmp_02037110;

typedef struct {
    u32 data[14];
    u8 f38;
    u8 f39;
    u8 f3a;
} UnkStruct_02037110;

void func_020d9ca0(void);
BOOL func_020d9ce4(UnkTmp_02037110 *);
void func_020d9d60(UnkTmp_02037110 *);

#pragma thumb on
BOOL func_02037110(UnkStruct_02037110 *o)
{
    UnkTmp_02037110 t;
    if (o->f38 != 0) {
        return TRUE;
    }
    if (o->f3a == 0) {
        return FALSE;
    }
    if (o->f39 != 0) {
        o->f38 = TRUE;
        return TRUE;
    }
    func_020d9ca0();
    if (!func_020d9ce4(&t)) {
        o->f3a = FALSE;
        return FALSE;
    }
    func_020d9d60(&t);
    o->f38 = TRUE;
    return TRUE;
}
#pragma thumb reset
