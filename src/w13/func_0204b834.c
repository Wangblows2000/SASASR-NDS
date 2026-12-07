#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u32 f4; u8 f8[0x40]; } UnkEnt_0204b834;
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u8 f10[8]; } UnkRec_0204b834;
typedef struct { u32 f0; u32 f4; u32 f8; } UnkG_0204b834;
extern UnkEnt_0204b834 *data_021184d8[];
extern UnkG_0204b834 data_02118480;
extern UnkRec_0204b834 data_02118670[];
extern u8 data_0210afd8[];
void func_0204b29c(void);
BOOL func_02054518(void *, void *);
void func_0206c61c(void *, void *);
void func_02054568(void *, s32);
void func_0204b834(void) {
    s32 j;
    u32 k;
    s32 i;
    func_0204b29c();
    for (j = 0; j < 6; j++) {
        if (data_021184d8[j]->f0 != 0 && (data_02118480.f8 == 0 || data_021184d8[j]->f4 != 1) &&
            func_02054518(data_021184d8[j]->f8, data_021184d8[j])) {
            k = data_021184d8[j]->f0;
            for (i = 0; i < 16; i++) {
                UnkRec_0204b834 *d = &data_02118670[i];
                if (d->fc != 0 && d->f8 == k) {
                    d->fc = 0;
                    func_0206c61c(d->f10, data_0210afd8);
                }
            }
            func_02054568(data_021184d8[j]->f8, 0);
            data_021184d8[j]->f0 = 0;
        }
    }
    for (i = 0; i < 16; i++) {
        UnkRec_0204b834 *d = &data_02118670[i];
        if (d->fc != 0 && d->f8 == 0) {
            d->fc = 0;
            func_0206c61c(d->f10, data_0210afd8);
        }
    }
}
#pragma thumb reset
