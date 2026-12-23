#ifndef LIBS_DWC_UTIL_UTIL_OBJ_VRAM_H
#define LIBS_DWC_UTIL_UTIL_OBJ_VRAM_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCUtilList DWCUtilList;
typedef struct DWCUtilObjVramAllocator DWCUtilObjVramAllocator;
typedef struct DWCUtilObjVramNode DWCUtilObjVramNode;
typedef struct DWCUtilStack DWCUtilStack;

struct DWCUtilObjVramNode {
    /* 000 */ struct DWCUtilObjVramNode *prev;
    /* 004 */ struct DWCUtilObjVramNode *next;  /* sorted by position */
    /* 008 */ u16 position;  /* in units of 128 bytes = 4 characters */
    /* 00a */ u16 length;  /* same unit */
};

struct DWCUtilObjVramAllocator {
    /* 000 */ DWCUtilObjVramNode nodes[0x20];
    /* 180 */ DWCUtilObjVramNode first;  /* position 300h */
    /* 18c */ DWCUtilObjVramNode last;  /* position 400h */
    /* 198 */ DWCUtilList *list;
    /* 19c */ DWCUtilStack *freeNodes;
};

#ifdef __cplusplus
extern "C" {
#endif

extern DWCUtilObjVramAllocator *sAllocators_util_obj_vram;

void DWCUtilObjVram_Init(void);
DWCUtilObjVramNode *DWCUtilObjVram_Alloc(s32 idx, s32 size, u8 fromHead, u32 *out);
void DWCUtilObjVram_Free(void *o);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_OBJ_VRAM_H */
