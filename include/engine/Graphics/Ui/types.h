#ifndef ENGINE_GRAPHICS_UI_TYPES_H
#define ENGINE_GRAPHICS_UI_TYPES_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Graphics/Ui/UiDrawLayer.h"
#include "engine/Graphics/Ui/UiKeyframeTrack.h"
#include "engine/Graphics/Ui/UiObjectRegistry.h"
#include "engine/Resource/ParamFile.h"

typedef struct UiColor UiColor;
typedef struct UiDrawLayer UiDrawLayer;
typedef struct UiGroup UiGroup;
typedef struct UiKeyframe UiKeyframe;
typedef struct UiKeyframeTrack UiKeyframeTrack;
typedef struct UiListNode UiListNode;
typedef struct UiMapNode UiMapNode;
typedef struct UiObject UiObject;
typedef struct UiObjectDef UiObjectDef;
typedef struct UiPackage UiPackage;
typedef struct UiPoint UiPoint;
typedef struct UiQuad UiQuad;
typedef struct UiScene UiScene;
typedef struct UiSceneManager UiSceneManager;

struct UiColor {
    /* 000 */ u8 r;
    /* 001 */ u8 g;
    /* 002 */ u8 b;
    /* 003 */ u8 a;
};

struct UiPoint {
    /* 000 */ s32 x;
    /* 004 */ s32 y;
};

struct UiQuad {
    /* 000 */ UiPoint corners[4];  /* pixels: left top, right top, right bottom, left bottom; -1 = none */
    /* 020 */ u8 isVisible;
    /* 021 */ u8 pad_21;
    /* 022 */ u16 layer;
};

struct UiObject {
    /* 000 */ void *vtable;
    /* 004 */ UiMapNode mapNode;  /* in gUiObjects */
    /* 018 */ UiListNode drawNode;  /* in drawLayer */
    /* 024 */ UiListNode updateNode;  /* in gUiSceneManager +4 head, +8 tail */
    /* 030 */ UiKeyframe current;  /* evaluated values; code writes here together with lockedChannels */
    /* 058 */ u32 interpolation;  /* UiInterpolation */
    /* 05c */ s32 startFrame;
    /* 060 */ s32 endFrame;
    /* 064 */ s32 loopFrame;  /* start != end: a loop continues here; start == end: turning point of the ping-pong */
    /* 068 */ s32 currentFrame;  /* moves by one per update */
    /* 06c */ StringKey queuedStartKeys[4];  /* +6c..+c0: animations of other objects started when this one ends */
    /* 07c */ StringKey queuedEndKeys[4];
    /* 08c */ StringKey queuedLoopKeys[4];
    /* 09c */ StringKey queuedObjectKeys[4];
    /* 0ac */ s32 queuedLoopCounts[4];
    /* 0bc */ u8 queuedInterpolations[4];
    /* 0c0 */ s16 queuedCount;
    /* 0c2 */ s16 loopsLeft;  /* 1 = endless; some copies use u16 */
    /* 0c4 */ u8 hasQueued;  /* no code of this segment sets it to 1 */
    /* 0c5 */ u8 pad_c5[3];
    /* 0c8 */ u32 pingPongPhase;  /* 0 start to loopFrame, 1 loopFrame to end */
    /* 0cc */ u16 isShownByKeyframe;  /* copy of current.isShown */
    /* 0ce */ u8 isVisible : 1;  /* Show / Hide */
    /* 0ce */ u8 isInDrawList : 1;
    /* 0ce */ u8 isInUpdateList : 1;
    /* 0ce */ u8 isPlaying : 1;
    /* 0ce */ u8 isDirty : 1;  /* geometry must be built again */
    /* 0ce */ u8 isDisabled : 1;  /* may not enter the lists */
    /* 0ce */ u8 screen : 2;  /* gUiCreateScreen: 0 top, 1 bottom screen; 1 selects list 0 of the draw layer, other values list 1 */
    /* 0cf */ u8 lockedChannels;  /* UiChannelFlags */
    /* 0d0 */ UiObjectDef *def;
    /* 0d4 */ UiKeyframeTrack *track;
    /* 0d8 */ UiGroup *parent;
    /* 0dc */ UiPackage *package;  /* set by text, texture and particles only */
    /* 0e0 */ UiObject *scissor;  /* SCIS object; its dirty bit is inherited */
    /* 0e4 */ UiObject *pointer;  /* PNTR object */
    /* 0e8 */ UiScene *scene;  /* +2d of the scene = paused */
    /* 0ec */ UiDrawLayer *drawLayer;
    /* 0f0 */ StringKey drawLayerKey;
    /* 0f4 */ UiObject *nextSibling;
    /* 0f8 */ UiQuad bounds;
};

struct UiSceneManager {
    /* 000 */ UiScene *sceneRoot;  /* AVL tree by UiScene.key */
    /* 004 */ UiListNode *updateHead;  /* objects whose Update runs each frame */
    /* 008 */ UiListNode *updateTail;
    /* 00c */ UiDrawLayer defaultLayer;  /* used for key 0 */
    /* 038 */ UiDrawLayer *layers;  /* searched by 02063390; always empty, nothing inserts */
    /* 03c */ StringKey createLayerKey;  /* given to new objects (020632c8); LoadScene sets it to 0 */
    /* 040 */ u8 isDrawDisabled;  /* Draw does nothing when set; no writer found */
};

#endif /* ENGINE_GRAPHICS_UI_TYPES_H */
