#include <w5/param.h>
extern UnkHash kLightPropAmbientColour[];

#pragma thumb on
void PointLight_SetFixedProperty(UnkStruct_Param *p, UnkHash h, u32 v) {
    if (h.v == kLightPropAmbientColour[3].v) {
        p->f54 = v;
    } else if (h.v == kLightPropAmbientColour[2].v) {
        p->f58 = v;
    }
}
#pragma thumb reset
