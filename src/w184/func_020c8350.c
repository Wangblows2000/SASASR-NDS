#include <nitro/types.h>
void func_020c87cc(void *o, s32 a);
#pragma thumb on
void func_020c8350(void **p, s32 a) {
    if (*(void *volatile *)p != 0) {
        func_020c87cc(*(void *volatile *)p, a);
    }
}
#pragma thumb reset
