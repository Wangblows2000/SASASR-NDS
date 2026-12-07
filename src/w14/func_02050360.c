#include <nitro/types.h>

typedef struct {
    void *f0;
    u32 f4;
} UnkArgs_02050360;

typedef struct {
    u8 pad0[0xc];
    UnkArgs_02050360 *fc;
    s32 f10;
    u8 f14[1];
} UnkReq_02050360;

extern void *data_027e018c;
extern void *data_02118478;
extern u8 *data_027e0064;
void *func_02043154(void *);
BOOL func_02041f6c(void *, u32);
u8 *func_0204ac08(void *, u32, s32);
BOOL func_02015054(void *, void *, void *);
void func_0206c650(void *, s32);

#pragma thumb on
void func_02050360(void *unused, UnkReq_02050360 *o)
{
    UnkArgs_02050360 *a;
    s32 ok;
    u32 i;
    void *x;
    u32 id;
    a = o->fc;
    ok = 1;
    x = a->f0;
    if (o->f10 > 1) {
        id = a->f4;
        if (func_02041f6c(func_02043154(data_027e018c), id)) {
            u8 *p = func_0204ac08(data_02118478, id, 1);
            if (p != 0 && !func_02015054(data_027e0064 + 0x174, x, p + 0xb))
                ok = 0;
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (func_02041f6c(func_02043154(data_027e018c), i)) {
                u8 *p = func_0204ac08(data_02118478, i, 1);
                if (p != 0 && !func_02015054(data_027e0064 + 0x174, x, p + 0xb))
                    ok = 0;
            }
        }
    }
    func_0206c650(o->f14, ok);
}
#pragma thumb reset
