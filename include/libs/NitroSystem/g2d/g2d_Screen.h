#ifndef LIBS_NITROSYSTEM_G2D_G2D_SCREEN_H
#define LIBS_NITROSYSTEM_G2D_G2D_SCREEN_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSystem/g3d/res_struct_accessor.h"

typedef struct BGSizeEntry BGSizeEntry;
typedef struct NNSG2dCharCanvas NNSG2dCharCanvas;
typedef struct NNSG2dCharacterPosInfo NNSG2dCharacterPosInfo;
typedef struct NNSG3dResDict NNSG3dResDict;
typedef struct NNSG3dResDictTreeNode NNSG3dResDictTreeNode;
typedef struct NNSG3dResMat NNSG3dResMat;
typedef struct NNSG3dResMatData NNSG3dResMatData;
typedef struct UnkCmp_020c321c UnkCmp_020c321c;
typedef struct UnkCmp_020c32f0 UnkCmp_020c32f0;
typedef struct UnkEnt_020fe218 UnkEnt_020fe218;
typedef struct UnkEnt_020fe238 UnkEnt_020fe238;
typedef struct UnkEnt_020fe290 UnkEnt_020fe290;
typedef struct UnkHdr_020c35b4 UnkHdr_020c35b4;
typedef struct UnkHdr_020c3a40 UnkHdr_020c3a40;
typedef struct UnkPal_020c321c UnkPal_020c321c;
typedef struct UnkPal_020c32f0 UnkPal_020c32f0;

struct BGSizeEntry {
    /* 000 */ u16 width;  /* pixels */
    /* 002 */ u16 height;
    /* 004 */ u16 sizeCode;  /* BGxCNT bits 14-15 */
};

struct NNSG2dCharacterPosInfo {
    /* 000 */ u16 srcPosX;  /* not read here */
    /* 002 */ u16 srcPosY;  /* characters; srcPosY * srcW characters are skipped in VRAM */
    /* 004 */ u16 srcW;
    /* 006 */ u16 srcH;  /* not read here */
};

struct NNSG3dResDict {
    /* 000 */ u8 revision;
    /* 001 */ u8 numEntry;
    /* 002 */ u16 sizeDictBlk;
    /* 004 */ u16 dummy_;
    /* 006 */ u16 ofsEntry;  /* to NNSG3dResDictEntryHeader */
    /* 008 */ NNSG3dResDictTreeNode node[1];  /* node[0] is the root; used from 16 entries on */
};

struct NNSG3dResMat {
    /* 000 */ u16 ofsDictTexToMatList;  /* data: NNSG3dResDictTexToMatIdxData */
    /* 002 */ u16 ofsDictPlttToMatList;  /* data: NNSG3dResDictPlttToMatIdxData */
    /* 004 */ NNSG3dResDict dict;  /* data: u32 offset of NNSG3dResMatData */
};

struct NNSG3dResMatData {
    /* 000 */ u16 itemTag;  /* 00..13 not read here */
    /* 002 */ u16 size;
    /* 004 */ u32 diffAmb;
    /* 008 */ u32 specEmi;
    /* 00c */ u32 polyAttr;
    /* 010 */ u32 polyAttrMask;
    /* 014 */ u32 texImageParam;  /* address and format are OR-ed in on bind; release keeps c00f0000 */
    /* 018 */ u32 texImageParamMask;  /* not read here */
    /* 01c */ u16 texPlttBase;  /* set on bind */
    /* 01e */ u16 flag;  /* not read here */
    /* 020 */ u16 origWidth;  /* texture size at conversion */
    /* 022 */ u16 origHeight;
    /* 024 */ fx32 magW;  /* real / original width */
    /* 028 */ fx32 magH;
};

struct UnkPal_020c321c {
    u32 fmt;
    u32 unk4;
    u32 size;
    void *data;
};

struct UnkCmp_020c321c {
    u16 num;
    u16 unk2;
    u16 *idx;
};

struct UnkPal_020c32f0 {
    u32 fmt;
    u32 unk4;
    u32 size;
    void *data;
};

struct UnkCmp_020c32f0 {
    u16 num;
    u16 unk2;
    u16 *idx;
};

struct UnkHdr_020c35b4 {
    u32 unk0;
    u16 unk4;
    u16 unk6;
};

struct UnkHdr_020c3a40 {
    u16 w;
    u16 h;
    u16 color;
    u16 type;
};

struct UnkEnt_020fe218 {
    u32 unk0;
    u32 unk4;
};

struct UnkEnt_020fe238 {
    u32 unk0;
    u32 unk4;
};

struct UnkEnt_020fe290 {
    u32 unk0;
    u32 unk4;
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkEnt_020fe218 kBGModeTable256x16Pltt_g2d_Screen[];
extern u8 kBGExtPlttCntOffset_g2d_Screen[];
extern UnkEnt_020fe238 kBGModeTableAffine_g2d_Screen[];
extern const BGSizeEntry kBGSizes256x16Pltt_g2d_Screen[];
extern const BGSizeEntry kBGSizesAffine_g2d_Screen[];
extern const BGSizeEntry kBGSizesText_g2d_Screen[];
extern UnkEnt_020fe290 kBGModeTableText_g2d_Screen[];
extern vu16 *kBGnCntAddr_g2di_BGManipulator[];
extern u32 sBGAreaOver_g2d_Screen;

const BGSizeEntry *SelectBGSize(const BGSizeEntry *tab, s32 w, s32 h);
void ChangeBGModeByTableMain(s32 p0);
void ChangeBGModeByTableSub(s32 p0);
void LoadBGPlttToExtendedPltt(s32 slot, const UnkPal_020c321c *pal, const UnkCmp_020c321c *cmp);
void LoadBGPlttToNormalPltt(s32 slot, const UnkPal_020c32f0 *pal, const UnkCmp_020c32f0 *cmp);
s32 GetBGExtPlttSlot(s32 p0);
void SetBGnControlToText(s32 bg, u32 size, u32 color, u32 scrBase, u32 chrBase);
void SetBGnControlToAffine(s32 bg, u32 size, u32 area, u32 scrBase, u32 chrBase);
void SetBGnControlTo256x16Pltt(s32 bg, u32 size, u32 area, u32 scrBase, u32 chrBase);
void BGAutoControlText(s32 bg, u32 color, s32 w, s32 h, u32 scrBase, u32 chrBase);
void BGAutoControlAffine(s32 bg, s32 w, s32 h, u32 scrBase, u32 chrBase);
void BGAutoControl256x16Pltt(s32 bg, s32 w, s32 h, u32 scrBase, u32 chrBase);
void LoadBGPltt(s32 p0, s32 p1, s32 p2, s32 p3);
void LoadScreenPltt(s32 bg, const u32 *p, const UnkHdr_020c35b4 *h, u32 p3);
void LoadBGCharacter(s32 bg, const NNSG2dCharCanvas *chr, const NNSG2dCharacterPosInfo *pos);
void LoadBGScreen(s32 bg, const NNSG3dResMatData *scr);
void BGAutoControl(s32 bg, s32 type, u32 color, s32 w, s32 h, u32 scrBase, u32 chrBase);
void CopyScreenRectText(u16 *dst, const NNSG3dResMat *src, s32 sx, s32 sy, s32 dx, s32 dy, s32 dw, s32 dh, s32 w, s32 h);
void CopyScreenRectAffine(u8 *dst, const NNSG3dResMat *scr, s32 sx, s32 sy, s32 dx, s32 dy, s32 dstW, s32 w, s32 h);
void CopyScreenRect256x16Pltt(u16 *dst, const NNSG3dResMat *scr, s32 sx, s32 sy, s32 dx, s32 dy, s32 dstW, s32 w, s32 h);
void NNS_G2dBGLoadElementsEx(s32 bg, const void *scr, const void *chr, const u32 *cfg, const void *pos, u32 p5);
void NNS_G2dBGSetup(s32 bg, const UnkHdr_020c3a40 *hdr, const void *chr, const u32 *cfg, const void *pos, u32 p5, u32 scrBase, u32 chrBase);
void NNS_G2dBGLoadScreenRect(void *dst, const NNSG3dResMat *src, s32 sx, s32 sy, s32 dx, s32 dy, s32 dw, s32 dh, s32 w, s32 h);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G2D_G2D_SCREEN_H */
