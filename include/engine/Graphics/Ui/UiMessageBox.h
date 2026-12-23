#ifndef ENGINE_GRAPHICS_UI_UIMESSAGEBOX_H
#define ENGINE_GRAPHICS_UI_UIMESSAGEBOX_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Graphics/Ui/types.h"
#include "engine/Resource/ParamFile.h"

typedef struct UiKeyframeTrack UiKeyframeTrack;
typedef struct UiMessageBox UiMessageBox;
typedef struct UiMessageBoxDef UiMessageBoxDef;
typedef struct UiObject UiObject;
typedef struct UnkStruct_func_02062ff0 UnkStruct_func_02062ff0;
typedef struct UnkStruct_func_02062ff0_Res UnkStruct_func_02062ff0_Res;
typedef struct UnkStruct_func_02062ff0_Sub UnkStruct_func_02062ff0_Sub;
typedef struct W19GroupFd0 W19GroupFd0;
typedef struct W19GroupRes W19GroupRes;
typedef struct W19Group_UiMessageBox_Draw W19Group_UiMessageBox_Draw;

struct UiMessageBox {
    /* 000 */ UiObject base;
    /* 11c */ UiMessageBoxDef *boxDef;
};

struct UiMessageBoxDef {
    /* 000 */ StringKey trackKey;
    /* 004 */ StringKey pointerKey;
    /* 008 */ UiKeyframeTrack *track;
    /* 00c */ UiObject *pointer;
    /* 010 */ u8 unk_10[0x2c];
    /* 03c */ StringKey unk_3c;  /* key of a linked object, resolved to +64; purpose not known */
    /* 040 */ u8 unk_40[0x24];
    /* 064 */ UiObject *unk_64;
    /* 068 */ s32 layer;
};

struct W19GroupRes {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u8 pad10[0xc];
    u32 count;
    u32 *keys;
};

struct W19GroupFd0 {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
};

struct UnkStruct_func_02062ff0_Sub {
    u32 f0;
    u32 f4;
    void *f8;
    void *fc;
};

struct UnkStruct_func_02062ff0_Res {
    u32 f0;
    u32 f4;
    UnkStruct_func_02062ff0_Sub *f8;
    u8 *fc;
};

struct UnkStruct_func_02062ff0 {
    void *vtbl;
    u8 pad4[0xca];
    u8 fce_lo : 6;
    u8 mode : 2;
    u8 fcf;
    UnkStruct_func_02062ff0_Res *fd0;
    void *fd4;
    u8 padd8[0xc];
    void *fe4;
    u8 pade8[0x34];
    UnkStruct_func_02062ff0_Sub *f11c;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 UiMessageBox_vtable[];

UnkStruct_func_02062ff0 *UiMessageBox_ctor(UnkStruct_func_02062ff0 *o, UnkStruct_func_02062ff0_Res *res);
void UiMessageBox_ResolveLinks(s32 p0);
s32 UiMessageBox_dtor(s32 p0);
s32 UiMessageBox_deletingDtor(s32 p0);
BOOL UiMessageBox_Draw(W19Group_UiMessageBox_Draw *g);
s32 UiMessageBox_GetSize(void);
s32 UiMessageBox_GetLayer(s32 p0);
s32 UiMessageBox_GetDef(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_UI_UIMESSAGEBOX_H */
