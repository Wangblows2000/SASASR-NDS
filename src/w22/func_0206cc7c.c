#include <nitro/types.h>
typedef struct {
    s32 a;
    s32 type;
} UnkVar_0206cc7c;
typedef struct {
    s32 n;
    u32 f4;
    UnkVar_0206cc7c *e;
} UnkTab_0206cc7c;
typedef struct {
    u32 a;
} UnkVal_0206cc7c;
void func_0206c650(UnkVar_0206cc7c *out, s32 x);
void func_0206c61c(UnkVar_0206cc7c *dst, UnkVar_0206cc7c *src);
#pragma thumb on
BOOL func_0206cc7c(void *self, UnkVal_0206cc7c v, s32 idx, UnkVar_0206cc7c *key, UnkVar_0206cc7c *val) {
    UnkTab_0206cc7c *t = (UnkTab_0206cc7c *)v.a;
    if (idx >= 0 && idx < t->n) {
        func_0206c650(key, idx);
        func_0206c61c(val, &t->e[idx]);
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset
