#include <nitro/types.h>

typedef struct {
    s32 f0;
    s32 f4;
} UnkStruct_020372ac;

extern void *data_021151ec;

BOOL func_0203c8f8(void *);
void func_0203c8fc(void *, s32);

#pragma thumb on
BOOL func_020372ac(UnkStruct_020372ac *o)
{
    BOOL r;
    if (!func_0203c8f8(data_021151ec)) {
        func_0203c8fc(data_021151ec, 0);
        r = FALSE;
    } else {
        r = FALSE;
        goto end;
    }
    if (o->f4 == 1) {
        r = TRUE;
    }
end:
    return r;
}
#pragma thumb reset
