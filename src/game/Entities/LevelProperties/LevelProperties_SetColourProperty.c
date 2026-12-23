#include <w5/param.h>
extern UnkHash kLevelPropBackgroundColour[];

#pragma thumb on
void LevelProperties_SetColourProperty(UnkStruct_Param *p, UnkHash h, u16 v) {
    if (h.v == kLevelPropBackgroundColour[4].v) {
        p->h50 = v;
    } else if (h.v == kLevelPropBackgroundColour[0].v) {
        p->h5e = v;
    }
}
#pragma thumb reset
