// data: 0x0210e390-0x0210e3a8
#include <nitro/types.h>
#include <w29/mb37c.h>

#pragma thumb on

#pragma explicit_zero_data on
u16 *data_0210e390[6] = {0};
#pragma explicit_zero_data reset

u16 func_0208abcc(s32 idx) {
    UnkStruct_0212037c *w = data_0212037c;
    data_0210e390[0] = &w->f2;
    data_0210e390[1] = &w->f4;
    data_0210e390[2] = &w->f6;
    data_0210e390[3] = &w->f8;
    data_0210e390[4] = &w->fa;
    data_0210e390[5] = &w->fc;
    return *data_0210e390[idx];
}

#pragma thumb reset
