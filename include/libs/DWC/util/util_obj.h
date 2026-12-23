#ifndef LIBS_DWC_UTIL_UTIL_OBJ_H
#define LIBS_DWC_UTIL_UTIL_OBJ_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCUtilList DWCUtilList;
typedef struct DWCUtilObj DWCUtilObj;
typedef struct DWCUtilObjAllocator DWCUtilObjAllocator;
typedef struct DWCUtilStack DWCUtilStack;
typedef struct GXOamAttr GXOamAttr;

struct DWCUtilObj {
    /* 000 */ struct DWCUtilObj *prev;
    /* 004 */ struct DWCUtilObj *next;  /* sorted by address */
    /* 008 */ GXOamAttr *oam;  /* first entry; result of GetOam + index */
    /* 00c */ u8 count;  /* number of entries */
    /* 00d */ u8 pad_d[3];
};

struct DWCUtilObjAllocator {
    /* 000 */ DWCUtilObj nodes[0x20];
    /* 200 */ DWCUtilObj first;  /* oam = entry 40h, count 0 */
    /* 210 */ DWCUtilObj last;  /* oam = behind entry 7fh */
    /* 220 */ DWCUtilList *list;
    /* 224 */ DWCUtilStack *freeNodes;
};

#ifdef __cplusplus
extern "C" {
#endif

extern DWCUtilObjAllocator *sAllocators_util_obj;

void DWCUtilObj_Init(void);
void DWCUtilObj_Shutdown(void);
void DWCUtilObj_Create(s32 idx, u32 n, BOOL fromHead);
void DWCUtilObj_Destroy(DWCUtilObj *o);
s32 DWCUtilObj_GetOam(u8 *p0, s32 p1);
s32 DWCUtilObj_GetOamCount(u8 *p0);
void DWCUtilObj_SetEffect(DWCUtilObj *o, s32 idx, u32 mode, u32 aff);
void DWCUtilObj_SetModeAndPalette(DWCUtilObj *o, s32 idx, u32 mode, u32 pal);
void DWCUtilObj_SetPosition(DWCUtilObj *o, s32 idx, s32 x, s32 y);
void DWCUtilObj_SetPriority(DWCUtilObj *o, s32 idx, u32 prio);
void DWCUtilObj_GetPosition(u8 *p0, s32 p1, u8 *p2, u8 *p3);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_OBJ_H */
