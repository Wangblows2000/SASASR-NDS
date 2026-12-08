#include <nitro/types.h>
typedef struct {
    s32 a;
    s32 type;
} UnkVar_0206ccec;
typedef struct {
    s32 n;
    u32 f4;
    UnkVar_0206ccec *e;
    u16 ref;
} UnkTab_0206ccec;
typedef struct {
    u32 a;
} UnkVal_0206ccec;
s32 func_0206a0a0(UnkVar_0206ccec *key);
void func_0206cfb8(UnkTab_0206ccec *t, s32 n);
void func_0206c61c(UnkVar_0206ccec *dst, UnkVar_0206ccec *src);
#pragma thumb on
BOOL func_0206ccec(void *self, UnkVal_0206ccec v, UnkVar_0206ccec *key, UnkVar_0206ccec *src) {
    UnkTab_0206ccec *t = (UnkTab_0206ccec *)v.a;
    s32 i;
    if (t->ref == 0xffff) {
        return FALSE;
    }
    i = func_0206a0a0(key);
    func_0206cfb8(t, i + 1);
    func_0206c61c(&t->e[i], src);
    return TRUE;
}
#pragma thumb reset
