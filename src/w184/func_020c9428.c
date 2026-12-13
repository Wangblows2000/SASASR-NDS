#include <nitro/types.h>
typedef struct { u8 pad[8]; s32 cur; s32 max; } UnkStruct_020c9428;
#pragma thumb on
void func_020c9428(UnkStruct_020c9428 *o) {
    if (o->cur < o->max) {
        o->cur++;
    }
}
#pragma thumb reset
