#include <nitro/types.h>

s32 func_020d88dc(u32 tag, u32 data, BOOL flag);

#pragma thumb on
void func_020da678(u32 word) {
    while (func_020d88dc(8, word, 0) != 0) {
    }
}
#pragma thumb reset
