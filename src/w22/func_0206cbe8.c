#include <nitro/types.h>
typedef struct {
    s32 a;
    s32 b;
} UnkVar_0206cbe8;
void func_0206c650(UnkVar_0206cbe8 *out, s32 x);
#pragma thumb on
BOOL func_0206cbe8(void *self, void *a, s32 op, UnkVar_0206cbe8 *b, UnkVar_0206cbe8 *c, UnkVar_0206cbe8 *out) {
    if (c->b == 0) {
        if (op == 0x14) {
            func_0206c650(out, 0);
        } else if (op == 0x15) {
            func_0206c650(out, 1);
        }
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset
