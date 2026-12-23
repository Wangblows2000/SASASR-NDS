#ifndef LIBS_NITROSYSTEM_GFD_GFD_LINKEDLISTPLTTVRAMMAN_H
#define LIBS_NITROSYSTEM_GFD_GFD_LINKEDLISTPLTTVRAMMAN_H

#include <nitro/types.h>
#include "base.h"

typedef struct NNSiGfdLnkPlttVramManager NNSiGfdLnkPlttVramManager;
typedef struct NNSiGfdLnkVramBlock NNSiGfdLnkVramBlock;
typedef struct NNSiGfdLnkVramMan NNSiGfdLnkVramMan;

struct NNSiGfdLnkVramMan {
    /* 000 */ NNSiGfdLnkVramBlock *pFreeList;
};

struct NNSiGfdLnkPlttVramManager {
    /* 000 */ NNSiGfdLnkVramMan mgr;
    /* 004 */ NNSiGfdLnkVramBlock *pBlockPool;  /* = data_02124168 */
    /* 008 */ u32 szByte;
    /* 00c */ void *pWork;
    /* 010 */ u32 szByteWork;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u32 mgr_gfd_LinkedListPlttVramMan;
extern u32 data_02124168;

s32 NNS_GfdGetLnkPlttVramManagerWorkSize(s32 p0);
void NNS_GfdInitLnkPlttVramManager(s32 p0, s32 p1, s32 p2, s32 p3);
u32 NNS_GfdAllocLnkPlttVram(u32 size, u32 is4pltt);
s32 NNS_GfdFreeLnkPlttVram(s32 p0);
void NNS_GfdResetLnkPlttVramState(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_GFD_GFD_LINKEDLISTPLTTVRAMMAN_H */
