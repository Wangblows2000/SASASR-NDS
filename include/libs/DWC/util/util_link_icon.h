#ifndef LIBS_DWC_UTIL_UTIL_LINK_ICON_H
#define LIBS_DWC_UTIL_UTIL_LINK_ICON_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCUtilLinkIcon DWCUtilLinkIcon;
typedef struct GXOamAttr GXOamAttr;
typedef struct UnkStruct_020fd4fc_DWCUtilLinkIcon_Create UnkStruct_020fd4fc_DWCUtilLinkIcon_Create;

struct DWCUtilLinkIcon {
    /* 000 */ GXOamAttr *oam;  /* at x 229, y 38 */
    /* 004 */ void *task;
    /* 008 */ s8 kind;  /* 0 or 1: cell set in 020fd4fc, read signed in 0207cc10 */
    /* 009 */ u8 pad_9[3];
};

struct UnkStruct_020fd4fc_DWCUtilLinkIcon_Create { u8 x0; u8 x1; u8 x2; u8 x3; };

#ifdef __cplusplus
extern "C" {
#endif

extern UnkStruct_020fd4fc_DWCUtilLinkIcon_Create kCells_util_link_icon[];
extern DWCUtilLinkIcon *sWork_util_link_icon;

void DWCUtilLinkIcon_Create(int idx);
void DWCUtilLinkIcon_Destroy(void);
void DWCUtilLinkIcon_UpdateTask(void *task);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_LINK_ICON_H */
