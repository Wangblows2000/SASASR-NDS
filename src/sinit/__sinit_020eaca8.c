// data: 0x02104480-0x02104490
#include <nitro/types.h>

s32 func_0203b000(void *self, const char *s); /* hash of s */

extern const char data_02104538[];
extern const char data_02104544[];
extern const char data_02104550[];
extern const char data_0210455c[];

/* This unit owns these variables; CW addresses them all from the first one. */
#pragma explicit_zero_data on
extern s32 data_02104480;
extern s32 data_02104484;
extern s32 data_02104488;
extern s32 data_0210448c;
s32 data_02104488 = 0;
s32 data_02104484 = 0;
s32 data_02104480 = 0;
s32 data_0210448c = 0;

#pragma opt_propagation off

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_020eaca8(void)
{
    const char *s;

    s = data_02104538;
    data_0210448c = func_0203b000(&data_0210448c, s);
    s = data_02104544;
    data_02104488 = func_0203b000(&data_02104488, s);
    s = data_02104550;
    data_02104484 = func_0203b000(&data_02104484, s);
    s = data_0210455c;
    data_02104480 = func_0203b000(&data_02104480, s);
}
#pragma thumb reset
#pragma section init end
