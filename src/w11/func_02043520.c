#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *vtbl;
    u32 f4;
    void *f8;
    u8 padc[0x30d4 - 0xc];
    u8 mq[0x20];
    void *msgs[0x20];
    u32 a;
    u32 f3178;
    u32 f317c;
    u32 f3180;
    u32 f3184;
    u8 f3188;
    u8 f3189;
    u8 f318a;
} UnkStruct_02043520;

extern s32 data_02117834;
BOOL func_020d712c(void *mq, void *msg, s32 flags);
void func_020d6d60(void *q);
void func_020436c4(void *heap, void *p);

BOOL func_02043520(UnkStruct_02043520 *o, void *msg, s32 max)
{
    s32 n = 0;
    while (!func_020d712c(o->mq, msg, 0)) {
        n++;
        if (max >= 0 && n > max) {
            data_02117834--;
            func_020436c4(o->f8, msg);
            return FALSE;
        }
        if (o->f3189 != 0 && o->f318a == 0) {
            func_020d6d60(&o->f3178);
        }
    }
    return TRUE;
}

#pragma thumb reset
