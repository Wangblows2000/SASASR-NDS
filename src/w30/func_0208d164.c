#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 obj[2][8];
} UnkStruct_021203a0;

extern UnkStruct_021203a0 *data_021203a0;
extern void func_020c5014(void *dst, void *font, s32 x, s32 y, s32 a4, u16 ch);

void func_0208d164(void *dst, s32 x, s32 y, s32 a3, u16 ch, s32 idx) {
    func_020c5014(dst, data_021203a0->obj[idx], x, y, a3, ch);
}

#pragma thumb reset
