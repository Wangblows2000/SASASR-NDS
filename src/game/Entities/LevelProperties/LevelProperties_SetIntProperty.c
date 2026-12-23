#include <w5/param.h>
extern UnkHash kLevelPropBackgroundColour[];

#pragma thumb on
void LevelProperties_SetIntProperty(UnkStruct_Param *p, UnkHash h, u32 v) {
    if (h.v == kLevelPropBackgroundColour[3].v) {
        p->f54 = v;
    } else if (h.v == kLevelPropBackgroundColour[2].v) {
        p->f58 = v;
    }
}
#pragma thumb reset
