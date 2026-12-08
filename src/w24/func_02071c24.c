#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 a;
    u64 b;
    u32 sel;
} UnkStruct_02074c98;

void func_02074c98(UnkStruct_02074c98 *p);

u64 func_02071c24(void) {
    UnkStruct_02074c98 s;
    func_02074c98(&s);
    if (s.sel != 0) {
        return s.a;
    }
    return s.b;
}

#pragma thumb reset
