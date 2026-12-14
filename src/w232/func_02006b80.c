#include <nitro/types.h>
#include <w1/g2s.h>
#pragma thumb on
#pragma opt_propagation off
typedef struct UnkStruct_02006b80 { u8 unk0[0x24]; void *unk24; } UnkStruct_02006b80;
extern u32 data_02103188;
void func_0203d52c(void *p, u32 mode);
#pragma always_inline on
static inline void SetBG2Control(int screenSize, int screenBase, int charBase) {
    W1_REG_DB_BG2CNT = (u16)((W1_REG_DB_BG2CNT & 0x43) | (screenSize << 14) | (screenBase << 8) | (charBase << 2));
}
void func_02006b80(UnkStruct_02006b80 *self) {
    int screenBase = 3;
    int charBase = 0;
    SetBG2Control(1, screenBase, charBase);
    func_0203d52c(self->unk24, data_02103188);
}
#pragma thumb reset
