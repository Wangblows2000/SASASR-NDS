#include <nitro/types.h>
extern s16 data_021028a8[];
void func_020c6ef8(void *o, s32 a, s32 b);
#pragma thumb on
void func_020c8360(void **p, s32 a, s32 i) {
    if (*(void *volatile *)p != 0) {
        func_020c6ef8(*(void *volatile *)p, a, data_021028a8[i]);
    }
}
#pragma thumb reset
