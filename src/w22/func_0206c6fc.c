#include <nitro/types.h>
typedef struct {
    union {
        float f;
        s32 i;
        u32 u;
        const char *s;
    } v;
    u32 type;
} UnkVar_0206c6fc;
s32 func_020e3870(const char *a, const char *b);
#pragma thumb on
BOOL func_0206c6fc(UnkVar_0206c6fc *a, UnkVar_0206c6fc *b) {
    if (a->type != b->type) {
        return FALSE;
    }
    switch (a->type) {
    case 1:
        if (a->v.f < b->v.f) {
            return TRUE;
        }
        return FALSE;
    case 2:
        if (a->v.i < b->v.i) {
            return TRUE;
        }
        return FALSE;
    case 3:
    case 4:
        if (a->v.u < b->v.u) {
            return TRUE;
        }
        return FALSE;
    case 5:
    case 6:
    default:
        if (func_020e3870(a->v.s, b->v.s) < 0) {
            return TRUE;
        }
        return FALSE;
    }
}
#pragma thumb reset
