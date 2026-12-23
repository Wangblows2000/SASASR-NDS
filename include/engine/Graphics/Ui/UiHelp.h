#ifndef ENGINE_GRAPHICS_UI_UIHELP_H
#define ENGINE_GRAPHICS_UI_UIHELP_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Graphics/Ui/types.h"
#include "engine/Resource/ParamFile.h"

typedef struct UiHelp UiHelp;
typedef struct UiHelpDef UiHelpDef;
typedef struct UiKeyframeTrack UiKeyframeTrack;
typedef struct UiObject UiObject;
typedef struct UnkStruct_func_02062f28 UnkStruct_func_02062f28;
typedef struct UnkStruct_func_02062f28_Res UnkStruct_func_02062f28_Res;
typedef struct UnkStruct_func_02062f28_Sub UnkStruct_func_02062f28_Sub;

struct UiHelp {
    /* 000 */ UiObject base;
    /* 11c */ UiHelpDef *helpDef;
};

struct UiHelpDef {
    /* 000 */ StringKey trackKey;
    /* 004 */ StringKey pointerKey;
    /* 008 */ UiKeyframeTrack *track;
    /* 00c */ UiObject *pointer;
    /* 010 */ s32 layer;
};

struct UnkStruct_func_02062f28_Sub {
    u32 f0;
    u32 f4;
    void *f8;
    void *fc;
};

struct UnkStruct_func_02062f28_Res {
    u32 f0;
    u32 f4;
    UnkStruct_func_02062f28_Sub *f8;
    u8 *fc;
};

struct UnkStruct_func_02062f28 {
    void *vtbl;
    u8 pad4[0xca];
    u8 fce_lo : 6;
    u8 mode : 2;
    u8 fcf;
    UnkStruct_func_02062f28_Res *fd0;
    void *fd4;
    u8 padd8[0xc];
    void *fe4;
    u8 pade8[0x34];
    UnkStruct_func_02062f28_Sub *f11c;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 UiHelp_vtable[];

UnkStruct_func_02062f28 *UiHelp_ctor(UnkStruct_func_02062f28 *o, UnkStruct_func_02062f28_Res *res);
s32 UiHelp_dtor(s32 p0);
s32 UiHelp_deletingDtor(s32 p0);
s32 UiHelp_GetSize(void);
void UiHelp_AddToDrawList(void);
void UiHelp_ResolveLinks(void);
s32 UiHelp_GetLayer(s32 p0);
s32 UiHelp_GetDef(s32 p0);
s32 UiHelp_Draw(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_UI_UIHELP_H */
