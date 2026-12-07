#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u32 f4; u8 pad8[0x40]; } UnkPool_0204b4c8;
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u8 f10[8]; } UnkEnt_0204b4c8;
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; } UnkHdr_0204b4c8;
extern u32 data_02118480;
extern UnkPool_0204b4c8 data_021187f0[];
extern UnkPool_0204b4c8 *data_021184d8[];
extern UnkHdr_0204b4c8 data_021184c8;
extern u8 data_0210afd8[];
extern UnkEnt_0204b4c8 data_021184f0[];
extern UnkEnt_0204b4c8 data_02118670[];
void func_0206c61c(void *, void *);
void func_02053b10(void);
void func_0204b4c8(void) {
    s32 i;
    s32 j;
    data_02118480 = 0;
    for (i = 0; i < 6; i++) {
        data_021187f0[i].f0 = 0;
        data_021187f0[i].f4 = 1;
        data_021184d8[i] = &data_021187f0[i];
    }
    data_021184c8.f0 = 0;
    data_021184c8.f4 = 0;
    data_021184c8.fc = 0;
    for (j = 0; j < 16; j++) {
        data_021184f0[j].fc = 0;
        func_0206c61c(data_021184f0[j].f10, data_0210afd8);
        data_02118670[j].fc = 0;
        func_0206c61c(data_02118670[j].f10, data_0210afd8);
    }
    func_02053b10();
}
#pragma thumb reset
