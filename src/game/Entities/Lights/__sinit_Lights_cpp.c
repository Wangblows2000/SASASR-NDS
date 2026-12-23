// data: 0x02104480-0x02104490
#include <nitro/types.h>

s32 NameHash_FromString(void *self, const char *s); /* hash of s */

extern const char data_02104538[];
extern const char data_02104544[];
extern const char data_02104550[];
extern const char data_0210455c[];

/* This unit owns these variables; CW addresses them all from the first one. */
#pragma explicit_zero_data on
extern s32 kLightPropAmbientColour;
extern s32 kLightPropLightColour;
extern s32 kLightPropOuterRadius;
extern s32 kLightPropInnerRadius;
s32 kLightPropOuterRadius = 0;
s32 kLightPropLightColour = 0;
s32 kLightPropAmbientColour = 0;
s32 kLightPropInnerRadius = 0;

#pragma opt_propagation off

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_Lights_cpp(void)
{
    const char *s;

    s = data_02104538;
    kLightPropInnerRadius = NameHash_FromString(&kLightPropInnerRadius, s);
    s = data_02104544;
    kLightPropOuterRadius = NameHash_FromString(&kLightPropOuterRadius, s);
    s = data_02104550;
    kLightPropLightColour = NameHash_FromString(&kLightPropLightColour, s);
    s = data_0210455c;
    kLightPropAmbientColour = NameHash_FromString(&kLightPropAmbientColour, s);
}
#pragma thumb reset
#pragma section init end
