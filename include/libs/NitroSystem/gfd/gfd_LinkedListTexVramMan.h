#ifndef LIBS_NITROSYSTEM_GFD_GFD_LINKEDLISTTEXVRAMMAN_H
#define LIBS_NITROSYSTEM_GFD_GFD_LINKEDLISTTEXVRAMMAN_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSystem/gfd/gfd_LinkedListPlttVramMan.h"

typedef struct NNSiGfdLnkTexVramManager NNSiGfdLnkTexVramManager;
typedef struct NNSiGfdLnkVramBlock NNSiGfdLnkVramBlock;
typedef struct NNSiGfdLnkVramMan NNSiGfdLnkVramMan;
typedef struct UnkStruct_020fe128 UnkStruct_020fe128;
typedef struct UnkStruct_020fe128_Tab UnkStruct_020fe128_Tab;

struct NNSiGfdLnkTexVramManager {
    /* 000 */ NNSiGfdLnkVramMan mgrNrm;  /* all formats except 4x4 */
    /* 004 */ NNSiGfdLnkVramMan mgr4x4;  /* = data_0212414c */
    /* 008 */ NNSiGfdLnkVramBlock *pBlockPool;  /* = data_02124150, unused nodes */
    /* 00c */ u32 szByte;  /* all managed texture VRAM */
    /* 010 */ u32 szByteFor4x4;  /* part of it for 4x4 textures, without the index area (half of it in slot 1) */
    /* 014 */ void *pWork;  /* node array */
    /* 018 */ u32 szByteWork;
};

struct UnkStruct_020fe128 {
    u32 size;
    u32 lo;
    u32 hi;
};

struct UnkStruct_020fe128_Tab {
    UnkStruct_020fe128 e[4];
};

#ifdef __cplusplus
extern "C" {
#endif

extern const UnkStruct_020fe128_Tab data_020fe128;
extern u32 mgr_gfd_LinkedListTexVramMan;
extern u32 data_0212414c;
extern u32 data_02124150;

void NNS_GfdDumpLnkTexVramManagerEx(s32 p0, s32 p1, s32 p2);
s32 NNS_GfdGetLnkTexVramManagerWorkSize(s32 p0);
void NNS_GfdInitLnkTexVramManager(u32 a, u32 b, u32 c, u32 d, BOOL useDefault);
u32 NNS_GfdAllocLnkTexVram(u32 size, u32 is4x4);
s32 NNS_GfdFreeLnkTexVram(u32 key);
void NNS_GfdResetLnkTexVramState(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_GFD_GFD_LINKEDLISTTEXVRAMMAN_H */
