#ifndef LIBS_NITROSYSTEM_G3D_KERNEL_H
#define LIBS_NITROSYSTEM_G3D_KERNEL_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSystem/g2d/g2d_Screen.h"
#include "libs/NitroSystem/g3d/res_struct_accessor.h"

typedef struct NNSG3dResDict NNSG3dResDict;
typedef struct NNSG3dResDictPlttData NNSG3dResDictPlttData;
typedef struct NNSG3dResDictTexData NNSG3dResDictTexData;
typedef struct NNSG3dResDictTexToMatIdxData NNSG3dResDictTexToMatIdxData;
typedef struct NNSG3dResMat NNSG3dResMat;
typedef struct NNSG3dResPlttInfo NNSG3dResPlttInfo;
typedef struct NNSG3dResTex NNSG3dResTex;
typedef struct NNSG3dResTex4x4Info NNSG3dResTex4x4Info;
typedef struct NNSG3dResTexInfo NNSG3dResTexInfo;
typedef struct UnkMdlSet_020c5e68 UnkMdlSet_020c5e68;
typedef struct UnkMdlSet_020c5ed0 UnkMdlSet_020c5ed0;
typedef struct UnkMdl_020c5c08 UnkMdl_020c5c08;
typedef struct UnkMdl_020c5ca4 UnkMdl_020c5ca4;
typedef struct UnkMdl_020c5d7c UnkMdl_020c5d7c;
typedef struct UnkMdl_020c5e10 UnkMdl_020c5e10;
typedef struct UnkTex_020c5a34 UnkTex_020c5a34;
typedef struct UnkTex_020c5abc UnkTex_020c5abc;
typedef struct UnkTex_020c5c08 UnkTex_020c5c08;
typedef struct UnkTex_020c5cf8 UnkTex_020c5cf8;
typedef struct UnkTex_020c5d7c UnkTex_020c5d7c;
typedef struct W44ResDict W44ResDict;
typedef struct W44ResDictEntry W44ResDictEntry;

struct NNSG3dResDictPlttData {
    /* 000 */ u16 offset;
    /* 002 */ u16 flag;
};

struct NNSG3dResDictTexData {
    /* 000 */ u32 texImageParam;
    /* 004 */ u32 extraParam;
};

struct NNSG3dResDictTexToMatIdxData {
    /* 000 */ u16 offset;  /* to u8 material indices */
    /* 002 */ u8 numIdx;
    /* 003 */ u8 flag;  /* bit 0 = bound */
};

typedef u32 NNSGfdPlttKey;

struct NNSG3dResPlttInfo {
    /* 000 */ NNSGfdPlttKey vramKey;
    /* 004 */ u16 sizePltt;  /* >> 3 */
    /* 006 */ u16 flag;  /* bit 0 = loaded */
    /* 008 */ u16 ofsDict;  /* data: NNSG3dResDictPlttData; 0 = none */
    /* 00a */ u16 dummy_;
    /* 00c */ u32 ofsPlttData;
};

typedef u32 NNSGfdTexKey;

struct NNSG3dResTexInfo {
    /* 000 */ NNSGfdTexKey vramKey;
    /* 004 */ u16 sizeTex;  /* >> 3 */
    /* 006 */ u16 ofsDict;
    /* 008 */ u16 flag;  /* bit 0 = loaded */
    /* 00a */ u16 dummy_;
    /* 00c */ u32 ofsTex;
};

struct NNSG3dResTex4x4Info {
    /* 000 */ NNSGfdTexKey vramKey;
    /* 004 */ u16 sizeTex;  /* >> 3; the index data has half this size */
    /* 006 */ u16 ofsDict;
    /* 008 */ u16 flag;  /* bit 0 = loaded; bit 15 is what NNS_G3dResDefaultSetup tests for 4-color palettes */
    /* 00a */ u16 dummy_;
    /* 00c */ u32 ofsTex;
    /* 010 */ u32 ofsTexPlttIdx;
};

struct NNSG3dResTex {
    /* 000 */ u32 header[2];
    /* 008 */ NNSG3dResTexInfo texInfo;
    /* 018 */ NNSG3dResTex4x4Info tex4x4Info;
    /* 02c */ NNSG3dResPlttInfo plttInfo;
    /* 03c */ NNSG3dResDict dict;  /* data: NNSG3dResDictTexData */
};

struct W44ResDictEntry {
    u16 sizeUnit;
    u16 sizeHeader;
    u8 data[4];
};

struct UnkMdl_020c5d7c {
    u8 pad0[8];
    u32 ofsMat;
};

struct UnkTex_020c5d7c {
    u8 pad0[0x34];
    u16 ofsPlttDict;
};

struct UnkMdlSet_020c5e68 {
    u8 pad0[8];
    W44ResDict dict;
};

struct UnkMdl_020c5c08 {
    u8 pad0[8];
    u32 ofsMat;
};

struct UnkTex_020c5c08 {
    u8 pad0[0x3c];
    W44ResDict dict;
};

struct UnkMdl_020c5e10 {
    u8 pad0[8];
    u32 ofsMat;
};

struct UnkMdlSet_020c5ed0 {
    u8 pad0[8];
    W44ResDict dict;
};

struct UnkMdl_020c5ca4 {
    u8 pad0[8];
    u32 ofsMat;
};

struct UnkTex_020c5a34 {
    u8 pad0[8];
    u32 key0;
    u16 size0;
    u16 padE;
    u16 flags0;
    u16 pad12;
    u32 ofs0;
    u32 key1;
    u16 size1;
    u16 pad1E;
    u16 flags1;
};

struct UnkTex_020c5cf8 {
    u8 pad0[0x2c];
    u32 key;
};

struct UnkTex_020c5abc {
    u8 pad0[8];
    u32 texKey;
    u8 padc[0xc];
    u32 tex4x4Key;
};

#ifdef __cplusplus
extern "C" {
#endif

s32 NNS_G3dTexGetRequiredSize(u8 *p0);
s32 NNS_G3dTex4x4GetRequiredSize(u8 *p0);
void NNS_G3dTexSetTexKey(u8 *p0, s32 p1, s32 p2);
void NNS_G3dTexLoad(NNSG3dResTex *t, BOOL begin);
void NNS_G3dTexReleaseTexKey(UnkTex_020c5a34 *t, u32 *key0, u32 *key1);
s32 NNS_G3dPlttGetRequiredSize(u8 *p0);
void NNS_G3dPlttSetPlttKey(u8 *p0, s32 p1);
void NNS_G3dPlttLoad(u8 *p0, s32 p1);
s32 NNS_G3dPlttReleasePlttKey(u8 *p0);
void bindMdlTex_Internal_(NNSG3dResMat *ms, NNSG3dResDictTexToMatIdxData *e, UnkTex_020c5abc *tex, NNSG3dResDictTexData *data);
void releaseMdlTex_Internal_(NNSG3dResMat *m, NNSG3dResDictTexToMatIdxData *s);
BOOL NNS_G3dBindMdlTex(UnkMdl_020c5c08 *mdl, UnkTex_020c5c08 *tex);
void NNS_G3dReleaseMdlTex(UnkMdl_020c5ca4 *mdl);
void bindMdlPltt_Internal_(NNSG3dResMat *m, NNSG3dResDictTexToMatIdxData *s, UnkTex_020c5cf8 *tex, NNSG3dResDictPlttData *pl);
BOOL NNS_G3dBindMdlPltt(UnkMdl_020c5d7c *mdl, UnkTex_020c5d7c *tex);
void NNS_G3dReleaseMdlPltt(UnkMdl_020c5e10 *mdl);
BOOL NNS_G3dBindMdlSet(UnkMdlSet_020c5e68 *set, void *tex);
void NNS_G3dReleaseMdlSet(UnkMdlSet_020c5ed0 *set);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G3D_KERNEL_H */
