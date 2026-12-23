#ifndef LIBS_DWC_UTIL_UTIL_ICON_H
#define LIBS_DWC_UTIL_UTIL_ICON_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCUtilIcon DWCUtilIcon;
typedef struct GXOamAttr GXOamAttr;

struct DWCUtilIcon {
    /* 000 */ void *task;  /* list 1, priority 78 */
    /* 004 */ GXOamAttr *oam;
    /* 008 */ u8 palette;  /* index into kDWCUtilIconPalettes {e, 4, 5} */
    /* 009 */ u8 frame;  /* 0 to 27, cell = frame / 5 + 47 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kDWCUtilIconPalettes[];
extern DWCUtilIcon *sWork_util_icon;

void DWCUtilIcon_Create(int idx);
void DWCUtilIcon_Destroy(void);
void DWCUtilIcon_Task(void *task);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_ICON_H */
