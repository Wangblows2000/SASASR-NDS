#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u8 f10[8]; } UnkEnt_0204b29c;
typedef struct { u8 pad[0xc]; u32 n; } UnkCnt_0204b29c;
extern UnkCnt_0204b29c data_02118480;
extern UnkEnt_0204b29c data_021184f0[];
extern UnkEnt_0204b29c data_02118670[];
extern u8 data_0210afd8[];
void func_0206c61c(void *, void *);
void func_0204b29c(void) {
    u32 i;
    u32 j;
    i = 0;
    for (j = 0; j < data_02118480.n; j++) {
        for (; i < 16; i++) {
            UnkEnt_0204b29c *d = &data_02118670[i];
            if (d->fc == 0) {
                UnkEnt_0204b29c *s = &data_021184f0[j];
                d->f0 = s->f0;
                d->f4 = s->f4;
                d->fc = s->fc;
                d->f8 = s->f8;
                func_0206c61c(d->f10, s->f10);
                break;
            }
        }
        data_021184f0[j].fc = 0;
        func_0206c61c(data_021184f0[j].f10, data_0210afd8);
    }
    data_02118480.n = 0;
}
#pragma thumb reset
