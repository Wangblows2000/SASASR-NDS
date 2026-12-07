#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x3270];
    void *f3270;
} UnkStruct_02044288;

u32 func_020d83fc(void);
void func_020d8410(u32 s);
s32 func_020752dc(void *p);
void func_020752f4(void *p);

BOOL func_02044288(UnkStruct_02044288 *o)
{
    u32 s = func_020d83fc();
    BOOL r = func_020752dc(o->f3270) != 0 ? TRUE : FALSE;
    if (r) {
        func_020752f4(o->f3270);
    }
    func_020d8410(s);
    return r;
}

#pragma thumb reset
