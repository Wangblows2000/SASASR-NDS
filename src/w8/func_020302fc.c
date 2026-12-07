#include <nitro/types.h>

typedef struct {
    u8 pad0[0xace];
    u8 face;
} UnkRacer_020302fc;

typedef struct {
    u8 pad0[0x774];
    s32 f774;
} UnkStruct_020302fc;

extern UnkRacer_020302fc *data_027e0074[];

#pragma thumb on
s32 func_020302fc(UnkStruct_020302fc *o)
{
    s32 n = 0;
    s32 i;
    for (i = 0; i < o->f774; i++) {
        if (data_027e0074[i]->face == 0) {
            n++;
        }
    }
    return n;
}
#pragma thumb reset
