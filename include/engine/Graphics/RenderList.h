#ifndef ENGINE_GRAPHICS_RENDERLIST_H
#define ENGINE_GRAPHICS_RENDERLIST_H

#include <nitro/types.h>
#include "base.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Cam_02039c84 Cam_02039c84;
typedef struct Display Display;
typedef struct Drawable Drawable;
typedef struct Mtx33_01fff010 Mtx33_01fff010;
typedef struct Pad Pad;
typedef struct Plane Plane;
typedef struct RenderList RenderList;
typedef struct SceneLight SceneLight;
typedef struct Scene_01fff010_RenderList_Draw Scene_01fff010_RenderList_Draw;
typedef struct VecFx32 VecFx32;
typedef struct Vec_02039c84 Vec_02039c84;
typedef struct View View;
typedef struct View_02039c84 View_02039c84;

typedef enum RenderLayer {
    NUM_RENDER_LAYERS = 4
} RenderLayer;

struct Drawable {
    /* 000 */ const void *vtable;
    /* 004 */ u8 visible;  /* 00 vtable: 0 dtor, 4 deletingDtor, 8 Draw(steps, depth), c DrawAsync, 10 (Model: position or 0), 14 GetBounds(centre, radius, range) */
    /* 005 */ u8 pad_5[0x3];
    /* 008 */ s32 trackSection;  /* index in RenderList.sectionVisible, -1 = always drawn */
    /* 00c */ s16 listIndex;  /* place in its layer, -1 = not in the list */
    /* 00e */ u8 lightMode;  /* LightMode */
    /* 00f */ u8 layer;  /* RenderLayer */
};

struct Plane {
    /* 000 */ fx32 nx;
    /* 004 */ fx32 ny;
    /* 008 */ fx32 nz;
    /* 00c */ fx32 d;
};

struct RenderList {
    /* 000 */ s32 debugCameraDisabled;  /* name of seg11; cleared at the end of every draw (byte store) */
    /* 004 */ Drawable *items[4][512];
    /* 2004 */ s32 counts[4];
    /* 2014 */ u8 layerEnabled[4];
    /* 2018 */ u8 sectionVisible[32];
    /* 2038 */ struct View { VecFx32 eye, at, up; } view;
    /* 205c */ s32 debugCameraMode;  /* toggled by a pad combination when DebugMenu_IsPadEnabled allows it */
    /* 2060 */ s32 unk_2060;
    /* 2064 */ s32 unk_2064;
    /* 2068 */ s32 unk_2068;
    /* 206c */ s32 unk_206c;
    /* 2070 */ s32 unk_2070;
    /* 2074 */ s32 unk_2074;
    /* 2078 */ s32 unk_2078;
    /* 207c */ s32 unk_207c;
    /* 2080 */ s32 unk_2080;
    /* 2084 */ s32 debugYaw;
    /* 2088 */ s32 debugPitch;
    /* 208c */ fx32 fovy;
    /* 2090 */ VecFx32 debugPos;
    /* 209c */ u8 paused;  /* draw with time step 0 */
    /* 209d */ u8 pad_209d[0x3];
    /* 20a0 */ Plane planes[5];  /* frustum, world space >> 3; index 0 gives the depth */
    /* 20f0 */ u8 pad_20f0[0x4];
};

struct Mtx33_01fff010 {
    VecFx32 r[3];
};

struct Vec_02039c84 { fx32 x, y, z; };

struct View_02039c84 {
    Vec_02039c84 eye;
    Vec_02039c84 at;
    Vec_02039c84 up;
};

struct Cam_02039c84 {
    u8 f0;
    u8 pad1[0x2038 - 1];
    View_02039c84 view;     /* 0x2038 */
    s32 mode;               /* 0x205c */
    View_02039c84 game;     /* 0x2060 */
    s32 yaw;                /* 0x2084 */
    s32 pitch;              /* 0x2088 */
    fx32 fovy;              /* 0x208c */
    Vec_02039c84 pos;       /* 0x2090 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern Mtx33_01fff010 gCameraBasis;
extern Mtx33_01fff010 gCameraBasisUpright;
extern u8 sDebugCameraTouchReleased;
extern fx32 kDebugCameraProbeHeight;
extern void (*kLayerBeginFuncs[4])();
extern void (*kLayerEndFuncs[4])();
extern Pad *gPad;
extern SceneLight *gSceneLight;
extern int sDebugCameraLastTouchX;
extern u8 sAsyncDrawBusy[];
extern int sDebugCameraLastTouchY;
extern Display *gDisplay;

void RenderList_Draw(Scene_01fff010_RenderList_Draw *self, s32 n);
RenderList *RenderList_ctor(RenderList *self);
void RenderList_Clear(RenderList *self, s32 keep);
void RenderList_Add(s32 p0, u8 *p1, s32 p2);
void RenderList_RemoveUnchecked(RenderList *self, Drawable *item);
void RenderList_Remove(RenderList *self, Drawable *o);
void RenderList_SetLayer(RenderList *m, Drawable *o, int list);
void RenderList_OnAsyncDrawDone(void);
void RenderList_UpdateView(Cam_02039c84 *self);
void RenderList_BeginSpriteLayer(void);
void RenderList_EndSpriteLayer(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_RENDERLIST_H */
