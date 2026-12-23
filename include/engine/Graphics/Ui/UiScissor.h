#ifndef ENGINE_GRAPHICS_UI_UISCISSOR_H
#define ENGINE_GRAPHICS_UI_UISCISSOR_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Graphics/Ui/types.h"
#include "engine/Resource/ParamFile.h"

typedef struct UiKeyframeTrack UiKeyframeTrack;
typedef struct UiObject UiObject;
typedef struct UiScissor UiScissor;
typedef struct UiScissorDef UiScissorDef;
typedef struct UnkDef_0206508c UnkDef_0206508c;
typedef struct UnkStruct_0206508c UnkStruct_0206508c;

struct UiScissor {
    /* 000 */ UiObject base;
    /* 11c */ UiScissorDef *scissorDef;
};

struct UiScissorDef {
    /* 000 */ StringKey trackKey;
    /* 004 */ UiKeyframeTrack *track;  /* set by the constructor */
};

struct UnkDef_0206508c {
    u8 pad0[8];
    UiScissorDef *f8;
    u8 *fc;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 UiScissor_vtable[];

UnkStruct_0206508c *UiScissor_ctor(UnkStruct_0206508c *p, UnkDef_0206508c *def);
s32 UiScissor_dtor(s32 p0);
s32 UiScissor_deletingDtor(s32 p0);
s32 UiScissor_GetSize(void);
void UiScissor_UpdateTransform(void);
s32 UiScissor_GetLayer(void);
s32 UiScissor_GetDef(s32 p0);
s32 UiScissor_Draw(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_UI_UISCISSOR_H */
