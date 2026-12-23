#include <nitro/types.h>
typedef struct {
    s32 a;
    s32 b;
} UnkVar_0206cbc0;
void ScriptVariant_SetInt(UnkVar_0206cbc0 *out, s32 x);
#pragma thumb on
BOOL ScriptArrayType_BinaryOp(void *self, void *a, s32 op, UnkVar_0206cbc0 *b, UnkVar_0206cbc0 *c, UnkVar_0206cbc0 *out) {
    if (b->b == 0) {
        if (op == 0x14) {
            ScriptVariant_SetInt(out, 0);
        } else if (op == 0x15) {
            ScriptVariant_SetInt(out, 1);
        }
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset
