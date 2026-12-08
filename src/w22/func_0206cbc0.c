#include <nitro/types.h>
typedef struct {
    s32 a;
    s32 b;
} UnkVar_0206cbc0;
void func_0206c650(UnkVar_0206cbc0 *out, s32 x);
#pragma thumb on
BOOL func_0206cbc0(void *self, void *a, s32 op, UnkVar_0206cbc0 *b, UnkVar_0206cbc0 *c, UnkVar_0206cbc0 *out) {
    if (b->b == 0) {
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
