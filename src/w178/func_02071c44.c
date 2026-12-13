#include <nitro/types.h>

typedef struct {
    u32 unk0[4];
    u32 unk10;
} UnkStruct_02074c98;

void func_02074c98(UnkStruct_02074c98 *p);

#pragma thumb on
u32 func_02071c44(void) {
    UnkStruct_02074c98 s;
    func_02074c98(&s);
    return s.unk10;
}
#pragma thumb reset
