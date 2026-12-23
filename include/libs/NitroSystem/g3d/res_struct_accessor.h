#ifndef LIBS_NITROSYSTEM_G3D_RES_STRUCT_ACCESSOR_H
#define LIBS_NITROSYSTEM_G3D_RES_STRUCT_ACCESSOR_H

#include <nitro/types.h>
#include "base.h"

typedef struct NNSG3dResDictTreeNode NNSG3dResDictTreeNode;
typedef struct UnkName_020c6408 UnkName_020c6408;
typedef struct W44ResDict W44ResDict;

struct NNSG3dResDictTreeNode {
    /* 000 */ u8 refBit;
    /* 001 */ u8 idxLeft;
    /* 002 */ u8 idxRight;
    /* 003 */ u8 idxEntry;
};

struct W44ResDict {
    u8 revision;
    u8 numEntry;
    u16 sizeDictBlk;
    u16 dummy;
    u16 ofsEntry;
};

struct UnkName_020c6408 {
    u32 val[4];
};

#ifdef __cplusplus
extern "C" {
#endif

void *NNS_G3dGetResDataByName(const W44ResDict *dict, const UnkName_020c6408 *name);
s32 NNS_G3dGetMdlSet(u8 *p0);
s32 NNS_G3dGetTex(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G3D_RES_STRUCT_ACCESSOR_H */
