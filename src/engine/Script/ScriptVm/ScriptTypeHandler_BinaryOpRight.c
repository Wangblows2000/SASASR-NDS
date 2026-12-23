#include <nitro/types.h>
typedef struct {
    u32 f0;
    u32 f4;
} UnkStruct_func_02069acc;
void ScriptVariant_SetInt(void *p, s32 v);
#pragma thumb on
BOOL ScriptTypeHandler_BinaryOpRight(void *a0, void *a1, s32 msg, UnkStruct_func_02069acc *a, UnkStruct_func_02069acc *b, void *c) {
    if (msg == 0x14) {
        if (a->f4 == b->f4) {
            return FALSE;
        }
        ScriptVariant_SetInt(c, 0);
        return TRUE;
    }
    if (msg == 0x15) {
        if (a->f4 == b->f4) {
            return FALSE;
        }
        ScriptVariant_SetInt(c, 1);
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset
