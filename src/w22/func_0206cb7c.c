#include <nitro/types.h>
typedef struct {
    u32 a;
} UnkVal_0206cb7c;
void func_0206c650(void *out, s32 x);
void func_0206c63c(void *out, float x);
#pragma thumb on
BOOL func_0206cb7c(void *self, UnkVal_0206cb7c v, s32 type, void *out) {
    s32 *p = (s32 *)v.a;
    switch (type) {
    case 2:
        func_0206c650(out, *p);
        return TRUE;
    case 1:
        func_0206c63c(out, (float)*p);
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset
