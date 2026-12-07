#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x3180];
    u32 f3180;
    u32 f3184;
    u8 f3188;
} UnkStruct_02043608;

void func_020d6d2c(void *q);
void func_020d6df0(void);

void func_02043608(UnkStruct_02043608 *o, BOOL wait)
{
    while (o->f3188 == 0) {
        if (wait) {
            func_020d6d2c(&o->f3180);
        } else {
            func_020d6df0();
        }
    }
    o->f3188 = 0;
}

#pragma thumb reset
