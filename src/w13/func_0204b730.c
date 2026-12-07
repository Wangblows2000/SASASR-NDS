#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u32 f4; u8 f8[0x40]; } UnkEnt_0204b730;
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u8 f10[8]; } UnkRec_0204b730;
extern UnkEnt_0204b730 *data_021184d8[];
extern UnkRec_0204b730 data_02118670[];
extern u8 data_0210afd8[];
void func_0206c61c(void *, void *);
void func_02054568(void *, s32);
void func_0204b730(u32 key) {
    s32 j;
    s32 i;
    u32 k;
    for (j = 0; j < 6; j++) {
        k = data_021184d8[j]->f0;
        if (key == k) {
            for (i = 0; i < 16; i++) {
                UnkRec_0204b730 *d = &data_02118670[i];
                if (d->fc != 0 && d->f8 == k) {
                    d->fc = 0;
                    func_0206c61c(d->f10, data_0210afd8);
                }
            }
            func_02054568(data_021184d8[j]->f8, 0);
            data_021184d8[j]->f0 = 0;
        }
    }
}
#pragma thumb reset
