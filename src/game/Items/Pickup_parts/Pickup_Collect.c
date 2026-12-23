#include <nitro/types.h>
#include "base.h"

typedef struct AnimPlayer AnimPlayer;
typedef struct AnimSlot AnimSlot;
typedef struct AnimTrack AnimTrack;
typedef struct AnimatedSprite AnimatedSprite;
typedef struct BgScreen BgScreen;
typedef struct BoostPad BoostPad;
typedef struct Camera Camera;
typedef struct CameraManager CameraManager;
typedef struct CameraView CameraView;
typedef struct CellAnim CellAnim;
typedef struct CellInfo CellInfo;
typedef struct CharInfo CharInfo;
typedef struct Drawable Drawable;
typedef struct Entity Entity;
typedef struct Entity_vtbl Entity_vtbl;
typedef struct G_02019350 G_02019350;
typedef struct GameMode GameMode;
typedef struct GhostNode GhostNode;
typedef struct GhostTrack GhostTrack;
typedef struct Hud Hud;
typedef struct HudElement HudElement;
typedef struct HudElement_vtbl HudElement_vtbl;
typedef struct HudMessage HudMessage;
typedef struct HudMessageQueue HudMessageQueue;
typedef struct LapTimesPanel LapTimesPanel;
typedef struct MinimapItem MinimapItem;
typedef struct MissionEndMessages MissionEndMessages;
typedef struct Model Model;
typedef struct ModelAnim ModelAnim;
typedef struct ModelAnimFile ModelAnimFile;
typedef struct ModelAnimJoint ModelAnimJoint;
typedef struct ModelAnimState ModelAnimState;
typedef struct ModelData ModelData;
typedef struct ModelGeometry ModelGeometry;
typedef struct ModelLod ModelLod;
typedef struct ModelMaterial ModelMaterial;
typedef union MtxFx33 MtxFx33;
typedef struct NNSG2dAnimBankData NNSG2dAnimBankData;
typedef struct NNSG2dAnimController NNSG2dAnimController;
typedef struct NNSG2dAnimFrameData NNSG2dAnimFrameData;
typedef struct NNSG2dAnimSequenceData NNSG2dAnimSequenceData;
typedef struct NNSG2dAnmCallbackFunctor NNSG2dAnmCallbackFunctor;
typedef struct NNSG2dCellAnimation NNSG2dCellAnimation;
typedef struct NNSG2dCellData NNSG2dCellData;
typedef struct NNSG2dCellDataBank NNSG2dCellDataBank;
typedef struct NNSG2dCellOAMAttrData NNSG2dCellOAMAttrData;
typedef struct NNSG2dCellVramTransferData NNSG2dCellVramTransferData;
typedef struct NNSG2dCharacterData NNSG2dCharacterData;
typedef struct NNSG2dImageAttr NNSG2dImageAttr;
typedef struct NNSG2dImagePaletteProxy NNSG2dImagePaletteProxy;
typedef struct NNSG2dImageProxy NNSG2dImageProxy;
typedef struct NNSG2dPaletteCompressInfo NNSG2dPaletteCompressInfo;
typedef struct NNSG2dPaletteData NNSG2dPaletteData;
typedef struct NNSG2dPaletteSwapTable NNSG2dPaletteSwapTable;
typedef struct NNSG2dSRTControl NNSG2dSRTControl;
typedef struct NNSG2dScreenData NNSG2dScreenData;
typedef struct NNSG2dVRamLocation NNSG2dVRamLocation;
typedef struct NNSG2dVramTransferData NNSG2dVramTransferData;
typedef struct NameHash NameHash;
typedef struct NetErrorMenu NetErrorMenu;
typedef struct PaletteInfo PaletteInfo;
typedef struct PauseMenu PauseMenu;
typedef struct Pickup Pickup;
typedef struct Prop Prop;
typedef struct Race Race;
typedef struct Racer Racer;
typedef struct RacerAnimator RacerAnimator;
typedef struct RacerController RacerController;
typedef struct RacerCounters RacerCounters;
typedef struct RacerSoundSource RacerSoundSource;
typedef struct Random Random;
typedef struct RayHit RayHit;
typedef struct ResultsPanel ResultsPanel;
typedef struct ResultsPanelEntry ResultsPanelEntry;
typedef struct SafePoint SafePoint;
typedef struct ScreenInfo ScreenInfo;
typedef struct Sprite Sprite;
typedef struct TexAnim TexAnim;
typedef struct TexAnimEntry TexAnimEntry;
typedef struct TexAnimFile TexAnimFile;
typedef struct TexAnimState TexAnimState;
typedef struct TextureSlot TextureSlot;
typedef struct TrackCameraPoint TrackCameraPoint;
typedef struct TrackRay TrackRay;
typedef struct Trail Trail;
typedef struct Trap Trap;
typedef struct TripleShotHits TripleShotHits;
typedef struct UiFileBuffer UiFileBuffer;
typedef struct UiKeyframeBank UiKeyframeBank;
typedef struct UiKeyframeTrack UiKeyframeTrack;
typedef struct UiObjectDef UiObjectDef;
typedef struct UiObjectDefBlock UiObjectDefBlock;
typedef struct UiObjectDefList UiObjectDefList;
typedef struct UiPackage UiPackage;
typedef struct UiStringBlock UiStringBlock;
typedef struct UiStringTable UiStringTable;
typedef struct UiTextSource UiTextSource;
typedef struct VecFx32 VecFx32;
typedef struct Vehicle Vehicle;

#define HUD_MESSAGE_MAX 4

#define TRAIL_POINT_COUNT 32

typedef enum RacerCounterId {
    RACER_COUNTER_DISTANCE = 0,
    RACER_COUNTER_DRIFT_DISTANCE = 1,
    RACER_COUNTER_UNK_2 = 2,
    RACER_COUNTER_HITS_DEALT = 3,
    RACER_COUNTER_HITS_TAKEN = 4,
    RACER_COUNTER_RESPAWNS = 5,
    RACER_COUNTER_SCORE = 6,
    RACER_COUNTER_UNK_7 = 7,
    RACER_COUNTER_COLLECTED = 8,
    RACER_COUNTER_UNK_9 = 9,
    RACER_COUNTER_STARS = 10,
    RACER_COUNTER_ALL_STARS = 11,
    RACER_COUNTER_COUNT = 12
} RacerCounterId;

typedef enum VoiceGroup {
    VOICE_POSITIVE = 0,
    VOICE_NEGATIVE = 1,
    VOICE_WIN = 2,
    VOICE_LOSE = 3,
    VOICE_ATTACK = 4,
    VOICE_INTRO = 5,
    VOICE_ALL_STAR = 6,
    VOICE_GROUP_COUNT = 7
} VoiceGroup;

typedef enum RacerAnim {
    RACER_ANIM_BOOST = 0,
    RACER_ANIM_FLIP_OUT = 1,
    RACER_ANIM_SPIN_LEFT = 2,
    RACER_ANIM_SPIN_RIGHT = 3,
    RACER_ANIM_NEGATIVE_1 = 4,
    RACER_ANIM_NEGATIVE_2 = 5,
    RACER_ANIM_NEGATIVE_3 = 6,
    RACER_ANIM_POSITIVE_1 = 7,
    RACER_ANIM_POSITIVE_2 = 8,
    RACER_ANIM_POSITIVE_3 = 9,
    RACER_ANIM_TAUNT_1 = 10,
    RACER_ANIM_TAUNT_2 = 11,
    RACER_ANIM_TAUNT_3 = 12,
    RACER_ANIM_GO = 13,
    RACER_ANIM_SPEED = 14,
    RACER_ANIM_START_IDLE = 15,
    RACER_ANIM_DANCE = 16,
    RACER_ANIM_JUMP_TAKEOFF = 17,
    RACER_ANIM_JUMP_LAND = 18,
    RACER_ANIM_TRICK = 19,
    RACER_ANIM_JUMP_CYCLE = 20,
    RACER_ANIM_ALL_STAR_ON_1 = 21,
    RACER_ANIM_ALL_STAR_ON_2 = 22,
    RACER_ANIM_ALL_STAR_OFF_1 = 23,
    RACER_ANIM_ALL_STAR_OFF_2 = 24,
    RACER_ANIM_ALL_STAR_IDLE = 25,
    RACER_ANIM_ALL_STAR_CELEBRATE = 26,
    RACER_ANIM_TURN_LEFT = 27,
    RACER_ANIM_TURN_RIGHT = 28,
    RACER_ANIM_BRAKE = 29,
    RACER_ANIM_ALL_STAR_ACTION = 30,
    RACER_ANIM_ALL_STAR_ACTION_2 = 31,
    RACER_ANIM_COUNT = 32
} RacerAnim;

typedef enum GXTexFmt {
    GX_TEXFMT_NONE = 0,
    GX_TEXFMT_A3I5 = 1,
    GX_TEXFMT_PLTT4 = 2,
    GX_TEXFMT_PLTT16 = 3,
    GX_TEXFMT_PLTT256 = 4,
    GX_TEXFMT_COMP4x4 = 5,
    GX_TEXFMT_A5I3 = 6,
    GX_TEXFMT_DIRECT = 7
} GXTexFmt;

typedef enum PaletteUse {
    PALETTE_USE_OBJ = 1,
    PALETTE_USE_BG = 2
} PaletteUse;

typedef enum NNSG2dAnimationPlayMode {
    NNS_G2D_ANIMATIONPLAYMODE_INVALID = 0,
    NNS_G2D_ANIMATIONPLAYMODE_FORWARD = 1,
    NNS_G2D_ANIMATIONPLAYMODE_FORWARD_LOOP = 2,
    NNS_G2D_ANIMATIONPLAYMODE_REVERSE = 3,
    NNS_G2D_ANIMATIONPLAYMODE_REVERSE_LOOP = 4,
    NNS_G2D_ANIMATIONPLAYMODE_MAX = 5
} NNSG2dAnimationPlayMode;

typedef enum NNSG2dAnmCallbackType {
    NNS_G2D_ANMCALLBACKTYPE_NONE = 0,
    NNS_G2D_ANMCALLBACKTYPE_LAST_FRM = 1,
    NNS_G2D_ANMCALLBACKTYPE_SPEC_FRM = 2,
    NNS_G2D_ANMCALLBACKTYPE_EVER_FRM = 3
} NNSG2dAnmCallbackType;

typedef enum NNSG2dSRTControlType {
    NNS_G2D_SRTCONTROLTYPE_INVALID = 0,
    NNS_G2D_SRTCONTROLTYPE_SRT = 1
} NNSG2dSRTControlType;

typedef int GXOBJVRamModeChar;

struct NameHash {
    /* 000 */ u32 hash;
};

struct TexAnimState {
    /* 000 */ s32 frame;
    /* 004 */ TexAnim *anim;  /* shared "_texanim" data (TexAnim_Load) */
};

typedef s32 fx32;

struct VecFx32 {
    /* 000 */ fx32 x;
    /* 004 */ fx32 y;
    /* 008 */ fx32 z;
};

union MtxFx33 {
    /* 000 */ struct { fx32 _00, _01, _02, _10, _11, _12, _20, _21, _22; };
    /* 000 */ fx32 m[3][3];
    /* 000 */ fx32 a[9];
};

struct AnimSlot {
    /* 000 */ s32 loops;  /* times the end was reached */
    /* 004 */ ModelAnim *anim;
    /* 008 */ s32 userData;  /* stored and copied, no reader in this segment */
    /* 00c */ s32 mode;  /* AnimMode */
    /* 010 */ fx32 frame;
    /* 014 */ fx32 step;  /* speed * 0.5, frames per update */
    /* 018 */ fx32 speed;
    /* 01c */ u8 attached;  /* its state is in the list of the model */
};

struct ModelAnimState {
    /* 000 */ fx32 frame;
    /* 004 */ fx32 weight;
    /* 008 */ ModelAnim *anim;
    /* 00c */ u8 interpolate;  /* 1 = blend between two frames by the fraction of frame */
};

struct AnimPlayer {
    /* 000 */ struct Model *model;
    /* 004 */ AnimSlot current;  /* 24 */
    /* 024 */ ModelAnimState currentState;
    /* 034 */ AnimSlot next;  /* 54 */
    /* 054 */ ModelAnimState nextState;  /* being blended in */
    /* 064 */ u8 isBlending;
    /* 065 */ u8 pad_65[0x3];
    /* 068 */ AnimSlot queued;  /* 88 */
    /* 088 */ ModelAnimState queuedState;
    /* 098 */ u8 hasQueued;  /* read by Update; only ever cleared in this segment */
    /* 099 */ u8 pad_99[0x3];
    /* 09c */ ModelAnim *defaultAnim;
    /* 0a0 */ s32 defaultUserData;
    /* 0a4 */ fx32 defaultSpeed;
    /* 0a8 */ s32 blendFrame;
    /* 0ac */ s32 blendLength;
    /* 0b0 */ u8 snapBlend;  /* next weight is rounded to 0 or 1 */
};

struct AnimTrack {
    /* 000 */ s32 count;
    /* 004 */ s32 offset;
};

struct Sprite {
    /* 000 */ void **vtable;
    /* 004 */ CellInfo *cellInfo;  /* shared */
    /* 008 */ PaletteInfo *paletteInfo;  /* shared */
    /* 00c */ CharInfo *charInfo;  /* shared */
    /* 010 */ fx32 x;  /* pixels; y + 192.0 for the sub screen surface */
    /* 014 */ fx32 y;
    /* 018 */ fx32 scaleX;  /* 1.0; with scale 0 nothing is drawn */
    /* 01c */ fx32 scaleY;
    /* 020 */ s32 rotation;  /* 0..ffff = full turn */
    /* 024 */ s32 priority;  /* 1; written to the OBJ priority override, 0 = keep that of the cell */
    /* 028 */ u8 isVisible;
    /* 029 */ u8 flipH;  /* only used without rotation and scale */
    /* 02a */ u8 flipV;
    /* 02b */ u8 isTranslucent;  /* forces OBJ mode 1 (blend) */
    /* 02c */ u8 unk_2c;  /* 0, no reader found */
    /* 02d */ u8 pad_2d[0x3];
    /* 030 */ s32 cellIndex;  /* for AnimatedSprite: the last sequence index */
    /* 034 */ NameHash package;  /* package it was loaded from, also the key of cellInfo */
    /* 038 */ NameHash paletteKey;
    /* 03c */ NameHash charKey;
    /* 040 */ NameHash paletteKey2;  /* second copy of paletteKey, only written by Sprite_Load; not in AnimatedSprite */
};

struct AnimatedSprite {
    /* 000 */ Sprite base;
    /* 044 */ CellAnim *cellAnim;  /* owned; null when the package has no "CellAnim" */
    /* 048 */ s32 unk_48;  /* 0, no reader found */
};

typedef u32 ScreenMask;

struct BgScreen {
    /* 000 */ PaletteInfo *paletteInfo;
    /* 004 */ CharInfo *charInfo;
    /* 008 */ ScreenInfo *screenInfo;  /* owned */
    /* 00c */ ScreenMask screens;  /* all callers pass 2 */
    /* 010 */ s32 unk_10;  /* 0, no reader found */
    /* 014 */ struct { u32 charBase; u32 screenBase; } vram[2];  /* main, sub */
    /* 024 */ u8 isLoaded[2];
    /* 026 */ u8 pad_26[0x2];
    /* 028 */ NameHash package;
    /* 02c */ NameHash charKey;
    /* 030 */ NameHash paletteKey;
};

struct Entity {
    /* 000 */ const struct Entity_vtbl *vtable;
    /* 004 */ VecFx32 position;  /* zeroed by Entity Init */
    /* 010 */ MtxFx33 rotation;  /* identity by Entity Init */
    /* 034 */ VecFx32 scale;  /* 1.0 by Entity Init */
    /* 040 */ Model *model;
    /* 044 */ NameHash id;  /* compared in EntityManager_FindById */
    /* 048 */ u8 unk_48;  /* set to 1 by Entity Init */
    /* 049 */ u8 isActive;  /* EntityManager_Update skips the entity when 0 */
    /* 04a */ u8 pad_4a[0x2];
    /* 04c */ void *unk_4c;  /* object deleted by the Entity destructor */
};

struct Entity_vtbl {
    void (*dtor)(Entity *self);
    void (*deletingDtor)(Entity *self);
    void (*Update)(Entity *self);
    BOOL (*Init)(Entity *self, void *params);
    NameHash (*GetTypeHash)(Entity *self);
    void (*Draw)(Entity *self);
    void (*SetIntProperty)(Entity *self, NameHash key, s32 value);
    void (*unk_1c)(Entity *self);
    void (*SetFixedProperty)(Entity *self, NameHash key, fx32 value);
    void (*SetVectorProperty)(Entity *self, NameHash key, const VecFx32 *value);
    void (*SetColourProperty)(Entity *self, NameHash key, u16 value);
    void (*SetEnumProperty)(Entity *self, NameHash key, NameHash value);
    void (*SetBoolProperty)(Entity *self, NameHash key, BOOL value);
    void (*SetStringProperty)(Entity *self, NameHash key, const char *value);
    void (*SetVisible)(Entity *self, BOOL visible);
};

struct BoostPad {
    /* 000 */ Entity base;
    /* 050 */ s32 cooldown;  /* 10 frames after a boost */
    /* 054 */ s32 pathNode;
    /* 058 */ u8 ownsTexAnim;  /* this pad created sBoostPadTexAnim and advances sBoostPadTexAnimState */
};

struct Camera {
    /* 000 */ void *vtable;
    /* 004 */ CameraManager *manager;
};

struct CameraView {
    /* 000 */ VecFx32 eye;
    /* 00c */ VecFx32 at;
    /* 018 */ VecFx32 up;
    /* 024 */ fx32 fov;  /* degrees; multiplied by 47h/1000h = pi/180 before use */
};

struct CameraManager {
    /* 000 */ Camera *cameras[7];  /* by CameraId */
    /* 01c */ Camera *current;
    /* 020 */ s32 currentId;  /* CameraId */
    /* 024 */ Entity *target;  /* normally the local Racer; others compare it with their racer */
    /* 028 */ CameraView view;  /* start: eye 0, at (1,0,0), up (0,1,0), fov 10 */
    /* 050 */ CameraView blendFrom;  /* view at the last camera switch, at moved to eye + direction * 100 */
    /* 078 */ s32 blendFrames;  /* length of the blend; 0 = cut */
    /* 07c */ s32 blendFramesLeft;
    /* 080 */ u8 isFadingIn;  /* 1 until the first white fade has ended */
    /* 081 */ u8 pad_81[0x3];
    /* 084 */ fx32 blendWeight;  /* weight of blendFrom, from 1.0 to 0, moved by a spring */
    /* 088 */ fx32 blendVelocity;
};

typedef void (*NNSG2dAnmCallBackPtr)(u32 param, fx32 currentTime);

struct NNSG2dAnmCallbackFunctor {
    /* 000 */ NNSG2dAnmCallbackType type;
    /* 004 */ u32 param;
    /* 008 */ NNSG2dAnmCallBackPtr pFunc;  /* gets the frame index instead of the time for types 2 and 3 */
    /* 00c */ u16 frameIdx;
    /* 00e */ u16 pad_e;
};

struct NNSG2dAnimController {
    /* 000 */ NNSG2dAnimFrameData *pCurrent;
    /* 004 */ NNSG2dAnimFrameData *pActiveCurrent;  /* last current frame with a duration other than 0 */
    /* 008 */ BOOL bReverse;  /* flipped at each end by the reverse play modes */
    /* 00c */ BOOL bActive;
    /* 010 */ fx32 currentTime;  /* inside the current frame */
    /* 014 */ fx32 speed;  /* 1000 = normal; negative plays backwards */
    /* 018 */ NNSG2dAnimationPlayMode overriddenPlayMode;  /* 0 = use the one of the sequence */
    /* 01c */ const NNSG2dAnimSequenceData *pAnimSequence;
    /* 020 */ NNSG2dAnmCallbackFunctor callbackFunctor;
};

struct NNSG2dSRTControl {
    /* 000 */ NNSG2dSRTControlType type;
    /* 004 */ fx32 scaleX;  /* 1000 after init */
    /* 008 */ fx32 scaleY;
    /* 00c */ s16 transX;
    /* 00e */ s16 transY;
    /* 010 */ u16 rotZ;
    /* 012 */ u16 srtAffineFlags;  /* which values were set */
    /* 014 */ u32 unk_14[2];  /* cleared by NNSi_G2dSrtcSetInitialValue, no other use seen */
};

struct NNSG2dCellAnimation {
    /* 000 */ NNSG2dAnimController animCtrl;
    /* 030 */ const NNSG2dCellData *pCurrentCell;
    /* 034 */ const NNSG2dCellDataBank *pCellDataBank;
    /* 038 */ s32 cellTransferStateHandle;  /* 1 = no VRAM transfer animation */
    /* 03c */ NNSG2dSRTControl srtCtrl;
};

struct CellAnim {
    /* 000 */ CellInfo *cellInfo;
    /* 004 */ const NNSG2dAnimBankData *animBank;
    /* 008 */ NNSG2dCellAnimation animation;  /* size 58; speed at +14 (this +1c), cell bank at +34, transfer handle +38 = -1 */
    /* 060 */ void *fileData;  /* new[]; freed by the destructor */
};

struct CellInfo {
    /* 000 */ u8 pad_0[0x10];
    /* 010 */ const NNSG2dCellDataBank *cellBank;  /* u16 cell count at +0 */
    /* 014 */ NameHash key;  /* hash of the package */
};

struct NNSG2dVRamLocation {
    /* 000 */ u32 baseAddrOfVram[3];
};

struct NNSG2dImageAttr {
    /* 000 */ u32 sizeS;  /* GXTexSizeS: log2(W) for 2D mapping, else W as stored */
    /* 004 */ u32 sizeT;
    /* 008 */ GXTexFmt fmt;
    /* 00c */ BOOL bExtendedPlt;  /* set to 0 */
    /* 010 */ u32 plttUse;  /* GXTexPlttColor0, set to 1 = colour 0 transparent */
    /* 014 */ GXOBJVRamModeChar mappingType;
};

struct NNSG2dImageProxy {
    /* 000 */ NNSG2dVRamLocation vramLocation;
    /* 00c */ NNSG2dImageAttr attr;
};

struct CharInfo {
    /* 000 */ u8 pad_0[0x10];
    /* 010 */ NNSG2dCharacterData *charData;  /* {u16 H, u16 W, pixelFmt, mapping, characterFmt, size, data} */
    /* 014 */ NNSG2dImageProxy imageProxy;  /* size 24; [1] main and [2] sub address at this +18 and +1c */
    /* 038 */ u32 vram[2];  /* main, sub: OBJ byte offset for a sprite, character base for a background */
    /* 040 */ ScreenMask screens;  /* fixed when the object is first loaded */
    /* 044 */ u8 isLoaded[2];  /* main, sub */
    /* 046 */ u8 pad_46[0x2];
    /* 048 */ NameHash key;
    /* 04c */ s32 useCount;  /* users of the video memory */
};

struct Drawable {
    /* 000 */ const void *vtable;
    /* 004 */ u8 visible;  /* 00 vtable: 0 dtor, 4 deletingDtor, 8 Draw(steps, depth), c DrawAsync, 10 (Model: position or 0), 14 GetBounds(centre, radius, range) */
    /* 005 */ u8 pad_5[0x3];
    /* 008 */ s32 trackSection;  /* index in RenderList.sectionVisible, -1 = always drawn */
    /* 00c */ s16 listIndex;  /* place in its layer, -1 = not in the list */
    /* 00e */ u8 lightMode;  /* LightMode */
    /* 00f */ u8 layer;  /* RenderLayer */
};

typedef u32 StringKey;

struct GameMode {
    /* 000 */ u8 pad_0[0x4];
    /* 004 */ u32 previousTimer;  /* race timer of the last frame, frames */
};

struct GhostNode {
    /* 000 */ s16 x;  /* whole units */
    /* 002 */ s16 y;
    /* 004 */ s16 z;
    /* 006 */ s8 dirX;  /* velocity direction >> 6 */
    /* 007 */ s8 dirZ;
};

struct GhostTrack {
    /* 000 */ GhostNode *nodes;
    /* 004 */ s32 count;
};

struct UiTextSource {
    /* 000 */ void **vtable;  /* 0 GetText(self, char **buffer), 4 dtor, 8 deletingDtor: NOT the usual dtor first order */
    /* 004 */ const char *text;  /* buffer of the owner */
};

struct HudMessage {
    /* 000 */ u32 textKey;
    /* 004 */ s32 who;
    /* 008 */ s32 frames;
};

struct HudMessageQueue {
    /* 000 */ Hud *hud;
    /* 004 */ HudMessage entries[HUD_MESSAGE_MAX];
    /* 034 */ s32 count;
    /* 038 */ s32 head;
    /* 03c */ s32 timer;  /* frames the message is shown */
    /* 040 */ u8 isWrongWay;  /* Hud_SetWrongWay */
    /* 041 */ u8 isShowingWrongWay;
    /* 042 */ u8 pad_42[0x2];
    /* 044 */ s32 state;  /* HudMessageState */
    /* 048 */ UiTextSource textSource;
    /* 050 */ char text [0x80];
};

struct Hud {
    /* 000 */ Drawable base;
    /* 010 */ u8 isEntered;  /* draw only when set */
    /* 011 */ u8 pad_11[0x3];
    /* 014 */ Racer *racer;  /* passed to every Update */
    /* 018 */ UiPackage *package;  /* "FrontEnd/HUD2/HUD" in the current language */
    /* 01c */ BgScreen *tileBg;  /* "BG/%s/MAP_BGTile_%i", BG1 */
    /* 020 */ BgScreen *frameBg;  /* "BG/%s/MAP_BGFrame_%i", BG0 */
    /* 024 */ UiTextSource lapTimeSource;
    /* 02c */ char lapTimeText [10];  /* "%u:%02u:%03u" */
    /* 036 */ u16 enabledMask;
    /* 038 */ u8 isScreenVisible[2];  /* HudScreen */
    /* 03a */ u16 hideCount[2];  /* nested hides */
    /* 03e */ u8 pad_3e[0x2];
    /* 040 */ s32 elementCount;
    /* 044 */ s32 elementCapacity;  /* 10h, not checked */
    /* 048 */ HudElement **elements;
    /* 04c */ HudMessageQueue messages;
    /* 11c */ s16 countdownFrame;  /* 1 = off; "321" at 5, 50, 95; "GO" at 140 */
};

struct HudElement {
    /* 000 */ const struct HudElement_vtbl *vtable;
    /* 004 */ u16 mask;  /* 1 << HudElementType */
    /* 006 */ u8 screen;  /* HudScreen */
};

struct HudElement_vtbl {
    void (*dtor)(HudElement *self);
    void (*deletingDtor)(HudElement *self);
    void (*Update)(HudElement *self, Racer *racer);
    void (*Draw)(HudElement *self);
    void (*Enter)(HudElement *self);
    void (*Exit)(HudElement *self);
    void (*unk_18)(HudElement *self);
    void (*unk_1c)(HudElement *self);
    void (*Show)(HudElement *self);
    void (*Hide)(HudElement *self);
    void (*OnMessage)(HudElement *self, BOOL shown);
};

struct MinimapItem {
    /* 000 */ u8 isActive;
    /* 001 */ u8 pad_1[0x3];
    /* 004 */ s32 type;  /* MinimapItemType */
    /* 008 */ const char *spriteName;  /* loaded from "Sprites/MapIcons/%s" */
    /* 00c */ void *owner;  /* object that gives the position */
    /* 010 */ Sprite *sprite;
};

struct LapTimesPanel {
    /* 000 */ u8 isVisible;
    /* 001 */ u8 pad_1[0x3];
    /* 004 */ u32 lapCount;  /* GameData+b10 */
    /* 008 */ s32 lapTimes[5];
    /* 01c */ s32 totalTime;
    /* 020 */ s32 bestTime;
    /* 024 */ s32 bestLap;  /* index of the lap that flashes */
    /* 028 */ Sprite *totalLabel;
    /* 02c */ Sprite *lapRows[5];
    /* 040 */ Sprite *lapLabels[5];  /* cell = lap + 2 */
    /* 054 */ AnimatedSprite *totalDigits[8];
    /* 074 */ AnimatedSprite *lapDigits[5][8];  /* 0-9, 11 = colon */
};

struct MissionEndMessages {
    /* 000 */ Racer *racer;
    /* 004 */ s32 framesLeft;  /* 0xf0; fade at 60, race left at 0 */
};

struct Model {
    /* 000 */ const void *vtable;
    /* 004 */ u8 unk_4;
    /* 005 */ u8 pad_5[0x9];
    /* 00e */ u8 unk_e;
    /* 00f */ u8 pad_f[0x1];
    /* 010 */ struct AnimPlayer *animPlayer;  /* size b4, seg00 */
    /* 014 */ ModelLod *lods;
    /* 018 */ s32 currentLod;
    /* 01c */ s32 numLods;
    /* 020 */ VecFx32 *position;  /* pointers into the owner; defaults gVecZero, kMtx33Identity, gVecOne */
    /* 024 */ MtxFx33 *rotation;
    /* 028 */ VecFx32 *scale;
    /* 02c */ u8 pad_2c[0x1];
    /* 02d */ u8 setAmbient;  /* write the ambient colour in Model_Draw */
    /* 02e */ u8 autoLod;  /* choose the level by depth */
    /* 02f */ u8 hasBounds;  /* 0 = never culled */
    /* 030 */ fx32 radius;
    /* 034 */ VecFx32 centre;  /* model space */
    /* 040 */ u8 boundsUseRotation;
    /* 041 */ u8 boundsUseScale;
    /* 042 */ u8 pad_42[0x2];
    /* 044 */ fx32 drawRange;  /* factor of 4000.0 in the >> 3 scale of G3dState, so 1.0 = 32000.0 world units = far clip */
    /* 048 */ fx32 lastDepth;
    /* 04c */ u16 ambient;  /* RGB555 */
    /* 04e */ u16 lightColour;  /* LIGHT_OWN */
    /* 050 */ VecFx32 lightDirection;  /* LIGHT_OWN */
    /* 05c */ BOOL (*preDraw)(void *arg);
    /* 060 */ void *preDrawArg;  /* FALSE = do not draw */
    /* 064 */ void (*postDraw)(void *arg);
    /* 068 */ void *postDrawArg;
    /* 06c */ ModelAnimState *anims[2];
    /* 074 */ s32 numAnims;
    /* 078 */ TexAnimState *texAnim;
    /* 07c */ s32 unk_7c;  /* passed to ModelAnimState_Apply */
    /* 080 */ s32 unk_80;
    /* 084 */ s32 polygonId;  /* 1 = keep the ids of the display list */
};

struct ModelAnim {
    /* 000 */ void *unk_0;
    /* 004 */ NameHash key;  /* default package + name */
    /* 008 */ s32 refCount;
    /* 00c */ ModelAnimFile *data;  /* 0 while a streamed animation is not in memory */
    /* 010 */ NameHash package;
    /* 014 */ NameHash name;
    /* 018 */ u8 isStreamed;  /* 1 = created without loading, holds no resource reference */
    /* 019 */ u8 pad_19[0x3];
    /* 01c */ s32 fileSize;  /* 1 when loaded at once */
    /* 020 */ u8 *rotKeys;
    /* 024 */ s32 numRotKeys;  /* 1/256 turn */
    /* 028 */ fx32 *transKeys;
    /* 02c */ s32 numTransKeys;
    /* 030 */ fx32 *scaleKeys;
    /* 034 */ s32 numScaleKeys;
};

struct ModelAnimJoint {
    /* 000 */ AnimTrack rot[3];
    /* 018 */ AnimTrack trans[3];
    /* 030 */ AnimTrack scale[3];
};

struct ModelAnimFile {
    /* 000 */ u32 unk_00;
    /* 004 */ s32 numFrames;
    /* 008 */ s32 numJoints;
    /* 00c */ ModelAnimJoint joints[1];
};

struct ModelData {
    /* 000 */ void *unk_0;
    /* 004 */ u32 unk_4;
    /* 008 */ u32 unk_8;
    /* 00c */ u8 isDirty;  /* display list was changed by the CPU: ModelData_Draw flushes the data cache and clears it */
    /* 00d */ u8 billboardIgnoresParent;  /* billboard matrices are multiplied by the inverse of the model rotation */
    /* 00e */ u8 pad_e[0x2];
    /* 010 */ NameHash lastAnimKey;  /* animation state that is already in the display list */
    /* 014 */ s32 lastAnimFrame;
    /* 018 */ NameHash lastTexAnimKey;
    /* 01c */ s32 lastTexAnimFrame;
    /* 020 */ ModelGeometry *geometry;
    /* 024 */ NameHash package;
    /* 028 */ NameHash name;
    /* 02c */ fx32 radius;
    /* 030 */ VecFx32 centre;
    /* 03c */ u16 ambient;  /* last value of ModelData_SetAmbient, ffff = none */
    /* 03e */ u8 pad_3e[0x2];
    /* 040 */ TextureSlot *texSlots;
    /* 044 */ s32 numTexSlots;
    /* 048 */ u8 jointChannels[32];  /* starts as 0, 1, 2 ...: animation channel of each node */
};

struct ModelMaterial {
    /* 000 */ NameHash name;
    /* 004 */ s32 diffAmbOffset;  /* position of the DIF_AMB parameter in the display list, -1 = none */
    /* 008 */ s32 texMtxOffset;  /* position of the texture matrix, -1 = none */
    /* 00c */ u16 texWidth;
    /* 00e */ u16 texHeight;
};

struct ModelGeometry {
    /* 000 */ u32 unk_000;
    /* 004 */ s32 posShift;  /* vertices are stored >> posShift; Model_Draw shifts the scale left by it */
    /* 008 */ s32 numNodes;
    /* 00c */ s32 boundsShift;
    /* 010 */ s16 minX;
    /* 012 */ s16 minY;
    /* 014 */ s16 minZ;
    /* 016 */ s16 width;
    /* 018 */ s16 height;
    /* 01a */ s16 depth;
    /* 01c */ VecFx32 centre;
    /* 028 */ fx32 radius;
    /* 02c */ ModelMaterial materials[64];
    /* 42c */ u32 numMaterials;
    /* 430 */ u32 billboardMask;  /* one bit per node: turned completely to the camera */
    /* 434 */ u32 billboardUprightMask;  /* turned around the world y axis only */
    /* 438 */ NameHash nodeNames[32];
    /* 4b8 */ u32 displayListSize;
    /* 4bc */ u32 displayList[1];  /* starts with one record of 12h words per node: command, rotation 3x3 (word 1), translation (word 10), scale (word 13); then the packed commands */
};

struct ModelLod {
    /* 000 */ ModelData *data;
    /* 004 */ fx32 minDistance;
};

struct NNSG2dAnimBankData {
    /* 000 */ u16 numSequences;
    /* 002 */ u16 numTotalFrames;  /* not read here */
    /* 004 */ NNSG2dAnimSequenceData *pSequenceArrayHead;
    /* 008 */ NNSG2dAnimFrameData *pFrameArrayHead;
    /* 00c */ void *pAnimContents;
    /* 010 */ void *pStringBank;  /* not read here */
    /* 014 */ void *pExtendedData;  /* NNSG2dUserExDataBlock followed by NNSG2dUserExAnimAttrBank, or 0 */
};

struct NNSG2dAnimFrameData {
    /* 000 */ void *pContent;  /* NNSG2dAnimData, NNSG2dAnimDataSRT or NNSG2dAnimDataT */
    /* 004 */ u16 frames;  /* duration */
    /* 006 */ u16 pad_6;
};

struct NNSG2dAnimSequenceData {
    /* 000 */ u16 numFrames;
    /* 002 */ u16 loopStartFrameIdx;
    /* 004 */ u32 animType;  /* bits 0..15 NNSG2dAnimationElement, 16..31 NNSG2dAnimationType */
    /* 008 */ NNSG2dAnimationPlayMode playMode;
    /* 00c */ NNSG2dAnimFrameData *pAnmFrameArray;
};

struct NNSG2dCellData {
    /* 000 */ u16 numOAMAttrs;
    /* 002 */ u16 cellAttr;
    /* 004 */ NNSG2dCellOAMAttrData *pOamAttrArray;
};

struct NNSG2dCellDataBank {
    /* 000 */ u16 numCells;
    /* 002 */ u16 cellBankAttr;  /* bit 0: cells have a bounding rectangle, 16 bytes each */
    /* 004 */ NNSG2dCellData *pCellDataArrayHead;  /* OAM attributes follow the cell array */
    /* 008 */ u32 mappingMode;  /* NNSG2dCharacterDataMapingType, not read here */
    /* 00c */ NNSG2dVramTransferData *pVramTransferData;  /* or 0 */
    /* 010 */ void *pStringBank;  /* not read here */
    /* 014 */ void *pExtendedData;  /* NNSG2dUserExDataBlock followed by NNSG2dUserExCellAttrBank, or 0 */
};

struct NNSG2dCellOAMAttrData {
    /* 000 */ u16 attr0;
    /* 002 */ u16 attr1;
    /* 004 */ u16 attr2;
};

struct NNSG2dCellVramTransferData {
    /* 000 */ u32 srcDataOffset;
    /* 004 */ u32 szByte;
};

struct NNSG2dCharacterData {
    /* 000 */ u16 H;  /* in characters (1, 2, 4 .. 20) for 2D mapping, else copied to sizeT unchanged */
    /* 002 */ u16 W;
    /* 004 */ GXTexFmt pixelFmt;  /* 3 = 16 colours, 4 = 256 colours */
    /* 008 */ GXOBJVRamModeChar mapingType;  /* ored into DISPCNT bits 4 and 20..21; 0 = 2D */
    /* 00c */ u32 characterFmt;  /* not read here */
    /* 010 */ u32 szByte;
    /* 014 */ void *pRawData;
};

struct NNSG2dImagePaletteProxy {
    /* 000 */ GXTexFmt fmt;
    /* 004 */ BOOL bExtendedPlt;
    /* 008 */ NNSG2dVRamLocation vramLocation;
};

struct NNSG2dPaletteCompressInfo {
    /* 000 */ u16 numPalette;
    /* 002 */ u16 pad_2;
    /* 004 */ u16 *pPlttIdxTbl;  /* original palette number of each stored palette */
};

struct NNSG2dPaletteData {
    /* 000 */ GXTexFmt fmt;
    /* 004 */ BOOL bExtendedPlt;
    /* 008 */ u32 szByte;
    /* 00c */ void *pRawData;
};

struct NNSG2dPaletteSwapTable {
    /* 000 */ u16 paletteIndex[16];
};

struct NNSG2dScreenData {
    /* 000 */ u16 screenWidth;
    /* 002 */ u16 screenHeight;
    /* 004 */ u16 colorMode;
    /* 006 */ u16 screenFormat;
    /* 008 */ u32 szByte;
    /* 00c */ u32 rawData[1];
};

struct NNSG2dVramTransferData {
    /* 000 */ u32 szByteMax;
    /* 004 */ NNSG2dCellVramTransferData *pCellTransferDataArray;  /* offset from this struct */
};

struct NetErrorMenu {
    /* 000 */ s32 state;
    /* 004 */ u8 isExiting;  /* fade out has started */
    /* 005 */ u8 isOpen;
    /* 006 */ u8 isFatal;  /* error class 7 (NetStatus_GetErrorType): no button, the user must switch off */
    /* 007 */ u8 pad_7[0x1];
    /* 008 */ s32 inputDelay;  /* 6 when fatal, else 78h; the button icon appears at 0; 10 after disconnecting */
    /* 00c */ s32 connection;  /* NetManager_GetLinkType */
    /* 010 */ u8 isDisconnectSent;
    /* 011 */ u8 pad_11[0x3];
    /* 014 */ UiTextSource titleSource;
    /* 01c */ char title [0x20];  /* "%s %05d" with the error code */
    /* 03c */ s32 frontEndEntry;  /* for gFrontEndEntryPoint: 4 or 10 */
    /* 040 */ s32 frontEndOption;  /* for gFrontEndEntryOption: 0 offline, 1 wireless, 2 WFC */
};

struct PaletteInfo {
    /* 000 */ u8 pad_0[0x10];
    /* 010 */ NNSG2dPaletteData *paletteData;  /* {fmt 3 = 16 colours / 4 = 256, extended, size, data} */
    /* 014 */ NNSG2dPaletteCompressInfo *compressInfo;  /* {u16 count, u16 *palette index list} or null */
    /* 018 */ NNSG2dPaletteSwapTable swapTable;  /* u16[16]: palette in the file -> slot in use */
    /* 038 */ NNSG2dImagePaletteProxy paletteProxy;  /* size 14 */
    /* 04c */ u8 needsSwap;  /* some slot differs, so Sprite_Draw sets the swap table */
    /* 04d */ u8 pad_4d[0x3];
    /* 050 */ ScreenMask screens;
    /* 054 */ PaletteUse use;  /* 1 from Sprite_Load / AnimatedSprite_Load, 2 from BgScreen_Load */
    /* 058 */ u32 slots;  /* bits of the reserved palettes on the first screen of the mask */
    /* 05c */ u32 slotsSub;  /* bits on the sub screen when the mask is both screens */
    /* 060 */ u8 isLoaded;
    /* 061 */ u8 pad_61[0x3];
    /* 064 */ NameHash key;
    /* 068 */ s32 useCount;
};

struct PauseMenu {
    /* 000 */ s32 panelState;  /* PopupState of the option panel */
    /* 004 */ s32 confirmState;  /* PopupState of the "are you sure" popup */
    /* 008 */ s32 connection;  /* NetManager_GetLinkType: 0 none, 1 wireless host, 2 wireless client, 3 WFC */
    /* 00c */ s32 exitState;  /* PauseExitState */
    /* 010 */ u8 isOpen;
    /* 011 */ u8 isClosing;
    /* 012 */ u8 pad_12[0x2];
    /* 014 */ s32 inputDelay;  /* 6 frames */
    /* 018 */ s32 selected;
    /* 01c */ u32 panelKey;  /* UI_PAUSE_PANEL_2 or _3 */
    /* 020 */ s32 optionCount;  /* 1..3 */
    /* 024 */ s32 options[3];  /* PauseOption. Update searches 4 entries, the fourth is +30 */
    /* 030 */ s32 unk_30;  /* first argument of Open (Race+790), not read here */
    /* 034 */ u8 keepAudio;  /* second argument of Open: 1 = do not pause the audio */
    /* 035 */ u8 pad_35[0x3];
    /* 038 */ u32 unk_38;  /* only cleared by the ctor */
};

struct Pickup {
    /* 000 */ Entity base;
    /* 050 */ MtxFx33 baseRotation;
    /* 074 */ VecFx32 basePos;
    /* 080 */ s32 pathNode;
    /* 084 */ s32 respawnTimer;  /* 60 down to 0 */
    /* 088 */ u16 bobAngle;
    /* 08a */ u8 respawns;
};

struct Prop {
    /* 000 */ Entity base;
    /* 050 */ u32 packageHash;  /* Entity: +40 Model *model, +49 u8 active key of the package the model comes from */
    /* 054 */ u8 hideWhenDone;  /* hide the prop when the animation has ended */
    /* 055 */ u8 pad_55[0x3];
    /* 058 */ s32 startFrame;
    /* 05c */ ModelAnim *anim;  /* shared "_anim" data, may be NULL */
    /* 060 */ TexAnim *texAnim;  /* shared "_texanim" data, may be NULL */
    /* 064 */ TexAnimState texAnimState;  /* Model+78 points here */
};

struct TrackCameraPoint {
    /* 000 */ VecFx32 position;
    /* 00c */ s32 pathNode;  /* nearest node */
    /* 010 */ u8 isTourCamera;  /* used by the intro tour; the others follow the racer */
};

struct Race {
    /* 000 */ void *unk_0;
    /* 004 */ Model *skydome;  /* callbacks Race_BeginSkydomeDraw / _EndSkydomeDraw */
    /* 008 */ void *unk_8;
    /* 00c */ VecFx32 skydomePos;
    /* 018 */ MtxFx33 skydomeRot;
    /* 03c */ VecFx32 skydomeScale;  /* 24e.0 for theme 4, else 258.0 (hex) */
    /* 048 */ CameraManager *cameras;
    /* 04c */ Hud *hud;
    /* 050 */ PauseMenu *pauseMenu;
    /* 054 */ NetErrorMenu *netErrorMenu;  /* NULL offline */
    /* 058 */ ResultsPanel *resultsPanel;
    /* 05c */ MissionEndMessages *endMessages;
    /* 060 */ GameMode *mode;
    /* 064 */ s32 boostPadCount;
    /* 068 */ BoostPad *boostPads[64];
    /* 168 */ s32 pickupCount;
    /* 16c */ Pickup *pickups[64];
    /* 26c */ s32 cameraPointCount;
    /* 270 */ s32 tourPointCount;
    /* 274 */ TrackCameraPoint cameraPoints[64];
    /* 774 */ s32 racerCount;
    /* 778 */ s32 modeId;  /* copy of GameData+b08 */
    /* 77c */ s32 state;  /* RaceState */
    /* 780 */ s32 countdownFrames;  /* starts at b4 */
    /* 784 */ u8 introPlaying;
    /* 785 */ u8 someoneFinished;  /* set by the mode updates when the first racer is done */
    /* 786 */ u8 pad_786[0x2];
    /* 788 */ s32 demoCameraFrames;
    /* 78c */ u8 paused;
    /* 78d */ u8 pauseAllowed;
    /* 78e */ u8 netMenuOpen;
    /* 78f */ u8 messagePause;  /* pause made by the tutorial popup */
    /* 790 */ s32 pausedByPlayer;  /* net player, -1 = none */
    /* 794 */ u8 canStopWorld;  /* own pause menu may stop the race (no link) */
    /* 795 */ u8 pad_795[0x3];
    /* 798 */ u32 netStartFrame;  /* start or resume frame, network time */
    /* 79c */ u32 waitStartFrame;
    /* 7a0 */ u32 allLoadedFrame;
    /* 7a4 */ u8 restoreHudAfterMenu;
    /* 7a5 */ u8 pad_7a5[0x3];
    /* 7a8 */ s32 playTimeFrames;  /* each 60 add one second to SaveData+5c */
    /* 7ac */ u32 resultMask;  /* net players whose result has arrived */
    /* 7b0 */ s32 netWarning;  /* NetWarning */
    /* 7b4 */ u32 netWarningFrame;
    /* 7b8 */ u32 unk_7b8[3];
    /* 7c4 */ s32 timer;  /* +7c4 frames left */
    /* 7c8 */ u8 timerRunsAfterFinish;
    /* 7c9 */ u8 pad_7c9[0x3];
    /* 7cc */ u32 timerEndFrame;  /* network time */
    /* 7d0 */ VecFx32 startPositions[4];  /* from TriggerLocator P1Start..P4Start */
    /* 800 */ MtxFx33 startRotations[4];
    /* 890 */ u8 hasStartPositions;
};

struct RayHit {
    /* 000 */ VecFx32 pos;
    /* 00c */ fx32 dist;
    /* 010 */ VecFx32 normal;
    /* 01c */ s32 surface;  /* SurfaceMask bit */
    /* 020 */ s32 section;
    /* 024 */ u16 colour;
};

struct TrackRay {
    /* 000 */ VecFx32 pos;
    /* 00c */ VecFx32 dir;
    /* 018 */ s32 surfaceMask;
    /* 01c */ fx32 length;
    /* 020 */ s32 retryInterval;  /* calls between two full queries while nothing is hit */
    /* 024 */ u8 hit;
    /* 025 */ u8 isFresh;  /* 1 = result is from a full query, 0 = from the cached triangle */
    /* 026 */ u8 pad_26[0x2];
    /* 028 */ RayHit result;
    /* 050 */ VecFx32 v0;  /* cached triangle, grown by about 1.0 (track units >> 3) */
    /* 05c */ VecFx32 e1;
    /* 068 */ VecFx32 e2;
    /* 074 */ s32 timer;
};

struct Vehicle {
    /* 000 */ u8 pad_0[0x4];
    /* 004 */ VecFx32 pos;  /* Entity */
    /* 010 */ MtxFx33 rot;  /* Entity */
    /* 034 */ VecFx32 scale;  /* Entity */
    /* 040 */ struct Model *model;  /* Entity */
    /* 044 */ u8 pad_44[0x8];
    /* 04c */ struct ShadowModel *shadow;
    /* 050 */ VecFx32 bodyPos;
    /* 05c */ VecFx32 prevBodyPos;
    /* 068 */ VecFx32 wallTips[4];  /* end points of the wall probes, world space */
    /* 098 */ VecFx32 wallRoots[4];  /* start points of the probes, world space */
    /* 0c8 */ VecFx32 lastSweptPos;  /* start of the swept ray made every 4th call */
    /* 0d4 */ u8 forceProbe;
    /* 0d5 */ u8 oddFrame;  /* selects the wall probes 0,1 or 2,3 */
    /* 0d6 */ u8 pad_d6[0x2];
    /* 0d8 */ MtxFx33 bodyRot;
    /* 0fc */ MtxFx33 groundRot;
    /* 120 */ u8 onGround;
    /* 121 */ u8 justLanded;
    /* 122 */ u8 pad_122[0x2];
    /* 124 */ s32 airTime;
    /* 128 */ s32 groundTime;
    /* 12c */ VecFx32 wallNormal;
    /* 138 */ u8 isBlocked;  /* swept ray hit something between two positions */
    /* 139 */ u8 pad_139[0x3];
    /* 13c */ s32 wallHitMask;  /* bit n = probe n */
    /* 140 */ u8 pad_140[0x4];
    /* 144 */ s32 wheelIndex;  /* 0..3, the wheel ray cast in this frame */
    /* 148 */ VecFx32 wheelNormals[4];
    /* 178 */ VecFx32 wheelOffsets[4];
    /* 1a8 */ TrackRay groundRay;
    /* 220 */ TrackRay wheelRays[4];
    /* 400 */ TrackRay wallRays[5];  /* 0..3 probes, 4 swept ray */
};

struct RacerSoundSource {
    /* 000 */ s32 level;  /* 0 silent .. 5000 full */
    /* 004 */ s32 type;  /* vehicle type or trap type of the source */
    /* 008 */ fx32 distance;
    /* 00c */ Entity *source;
    /* 010 */ s32 state;  /* SoundSourceState */
};

struct RacerCounters {
    /* 000 */ Racer *racer;
    /* 004 */ s32 values[RACER_COUNTER_COUNT];
};

struct Random {
    /* 000 */ u64 x;
    /* 008 */ u64 mul;
    /* 010 */ u64 add;
};

struct SafePoint {
    /* 000 */ s32 node;
    /* 004 */ s32 lap;
    /* 008 */ VecFx32 pos;
};

struct TripleShotHits {
    /* 000 */ Racer *victims[2];
};

struct Racer {
    /* 000 */ Vehicle base;
    /* 658 */ u8 flashRequest;  /* set by a respawn */
    /* 659 */ u8 pad_659[0x3];
    /* 65c */ s32 timeSinceRespawn;
    /* 660 */ u8 resetSafePoints;
    /* 661 */ u8 playLandingAnim;
    /* 662 */ u8 pad_662[0x2];
    /* 664 */ s32 airFrames;
    /* 668 */ RacerSoundSource opponentSound;
    /* 67c */ RacerSoundSource trapSound;
    /* 690 */ s32 nearestTrapType;
    /* 694 */ fx32 nearestTrapDistance;
    /* 698 */ Trap *nearestTrap;
    /* 69c */ s32 gridIndex;
    /* 6a0 */ RacerController *controller;
    /* 6a4 */ RacerController *finishController;  /* AI, drives after the finish */
    /* 6a8 */ fx32 maxSpeed;  /* x14 x5 */
    /* 6ac */ fx32 enginePower;
    /* 6b0 */ fx32 initialBoostSpeed;
    /* 6b4 */ fx32 initialBoostEnginePower;
    /* 6b8 */ fx32 boostSpeed;  /* x5 */
    /* 6bc */ fx32 boostEnginePower;
    /* 6c0 */ fx32 maxReverseSpeed;
    /* 6c4 */ fx32 reverseEnginePower;
    /* 6c8 */ fx32 engineFriction;
    /* 6cc */ fx32 brakeStrength;
    /* 6d0 */ fx32 turnSpeed;
    /* 6d4 */ fx32 turnLimit;
    /* 6d8 */ fx32 unk_6d8;  /* turnSpeed and turnLimit times a constant; written, no reader found */
    /* 6dc */ fx32 unk_6dc;
    /* 6e0 */ fx32 turnDampening;
    /* 6e4 */ fx32 driftTurnSpeed;
    /* 6e8 */ fx32 driftTurnLimit;
    /* 6ec */ fx32 driftTurnDamp;
    /* 6f0 */ fx32 driftAssist;
    /* 6f4 */ fx32 driftControl;
    /* 6f8 */ fx32 driftMinAngle;
    /* 6fc */ fx32 driftMaxAngle;
    /* 700 */ fx32 driftTrackDirectionInfluence;  /* always 2.0 */
    /* 704 */ fx32 friction;
    /* 708 */ fx32 driftFriction;
    /* 70c */ fx32 driftSpeedIncrease;
    /* 710 */ fx32 airControl;
    /* 714 */ fx32 homingAirControl;
    /* 718 */ fx32 gravity;
    /* 71c */ fx32 collisionMultiplier;
    /* 720 */ s32 boostTime[3];  /* drift frames for a boost of 0.15, 0.5 and 1.0 */
    /* 72c */ s32 maxBoost;
    /* 730 */ s32 unk_730;
    /* 734 */ s32 unk_734;
    /* 738 */ s32 unk_738;
    /* 73c */ s32 unk_73c;
    /* 740 */ s32 unk_740;
    /* 744 */ s32 unk_744;
    /* 748 */ s32 gearCount;  /* 3, flyers 1 */
    /* 74c */ NameHash wheelFrontRight;  /* model part names */
    /* 750 */ NameHash wheelFrontLeft;
    /* 754 */ NameHash wheelBack;
    /* 758 */ NameHash propeller;
    /* 75c */ NameHash body;
    /* 760 */ NameHash unk_760;
    /* 764 */ RacerAnimator *animator;
    /* 768 */ Trail *trail;  /* Sonic, Shadow and Knuckles only */
    /* 76c */ Prop *allStarFxProp;  /* "BASE_ASFX" */
    /* 770 */ Prop *shieldProp;
    /* 774 */ Prop *boostFlames[2];  /* the second only when flameOffset.x > 0 */
    /* 77c */ VecFx32 flameScale;
    /* 788 */ VecFx32 flameOffset;  /* from sBoostFlameOffsets */
    /* 794 */ u16 flameColours[2];
    /* 798 */ s32 visibleFrames;  /* model was drawn; 0 hides the attached props */
    /* 79c */ Prop *pickupFxProp;
    /* 7a0 */ Prop *danceProp;  /* shown while danceTimer runs */
    /* 7a4 */ u16 danceColour;
    /* 7a6 */ u8 pad_7a6[0x2];
    /* 7a8 */ Prop *healthProps[3];  /* props health03, health02, health01, visible for health 1, 2, 3 */
    /* 7b4 */ RacerCounters counters;  /* seg07 */
    /* 7e8 */ MinimapItem minimapItem;
    /* 7fc */ s32 pathAssistTimer;
    /* 800 */ fx32 pathAssistSteer;
    /* 804 */ VecFx32 groundLight;
    /* 810 */ u8 isTargetable;
    /* 811 */ u8 pad_811[0x3];
    /* 814 */ s32 state;  /* RacerState */
    /* 818 */ s32 boostSoundState;  /* CueState */
    /* 81c */ s32 engineSoundState;
    /* 820 */ s32 gearShiftVolume;
    /* 824 */ s32 delayedCueTimer;
    /* 828 */ s32 delayedCueRepeat;
    /* 82c */ u32 delayedCue;
    /* 830 */ s32 volumeAttenuation;  /* by distance to the camera */
    /* 834 */ s32 controllerType;  /* ControllerType, seg06 */
    /* 838 */ s32 vehicleType;
    /* 83c */ s32 character;
    /* 840 */ fx32 steerInput;
    /* 844 */ u8 accelerate;
    /* 845 */ u8 brake;
    /* 846 */ u8 driftButton;
    /* 847 */ u8 pad_847[0x1];
    /* 848 */ u8 trickButton;
    /* 849 */ u8 pad_849[0x3];
    /* 84c */ s32 trickCount;
    /* 850 */ s32 unk_850;  /* set to 0 only */
    /* 854 */ fx32 boostStrength;
    /* 858 */ u8 pitchBackInput;  /* also: fire backwards */
    /* 859 */ u8 pitchForwardInput;
    /* 85a */ u8 isDrifting;
    /* 85b */ u8 pad_85b[0x1];
    /* 85c */ s32 driftTime;
    /* 860 */ s32 driftTimeout;
    /* 864 */ u8 driftAgainstTrack;
    /* 865 */ u8 driftSide;
    /* 866 */ u8 lookBehind;
    /* 867 */ u8 pad_867[0x1];
    /* 868 */ s32 unk_868;
    /* 86c */ fx32 gripRecovery;
    /* 870 */ u8 fireHeld;
    /* 871 */ u8 pad_871[0x3];
    /* 874 */ s32 fireDelay;
    /* 878 */ s32 pickupCount;
    /* 87c */ u8 isPickupUnlimited;
    /* 87d */ u8 prevFire;
    /* 87e */ u8 prevTrickInput;
    /* 87f */ u8 pad_87f[0x1];
    /* 880 */ s32 fireHeldFrames;
    /* 884 */ s32 netShotAge;
    /* 888 */ VecFx32 netShotPos;
    /* 894 */ u8 netTargets[3];
    /* 897 */ u8 pad_897[0x1];
    /* 898 */ s32 defencesHit;  /* challenge 44, tentative */
    /* 89c */ s32 immunityTimer;  /* +8a0 counts up, 0 at a hit; read by AiController_ShouldUsePickup */
    /* 8a0 */ s32 framesSinceHit;
    /* 8a4 */ s32 bumperHits;  /* challenge 43 */
    /* 8a8 */ u8 rocketStartReady;
    /* 8a9 */ u8 pad_8a9[0x3];
    /* 8ac */ s32 allStarBoostTimer;
    /* 8b0 */ VecFx32 postDriftDir;
    /* 8bc */ fx32 postDriftBlend;
    /* 8c0 */ u8 isSliding;  /* set with isDrifting at the start of a drift, cleared by hits; for net racers the drift bit; difference to isDrifting not clear */
    /* 8c1 */ u8 pad_8c1[0x3];
    /* 8c4 */ fx32 speed;
    /* 8c8 */ fx32 turnRate;
    /* 8cc */ fx32 driftTurnRate;
    /* 8d0 */ fx32 unk_8d0;
    /* 8d4 */ VecFx32 pathDirection;
    /* 8e0 */ s32 previousNode;
    /* 8e4 */ fx32 bodyPitch;  /* +8ec turns about the forward axis (proven); pitch is not proven */
    /* 8e8 */ fx32 bodyPitchKick;
    /* 8ec */ fx32 bodyRoll;
    /* 8f0 */ fx32 bodyRollKick;
    /* 8f4 */ u8 pad_8f4[0x8];
    /* 8fc */ s32 health;  /* 0..3, battle modes */
    /* 900 */ fx32 wheelAngle;
    /* 904 */ u8 isScraping;
    /* 905 */ u8 pad_905[0x3];
    /* 908 */ s32 spinOutTimer;  /* 30 */
    /* 90c */ s32 wallAssistTimer;
    /* 910 */ VecFx32 pendingImpulse;  /* push of a racer collision */
    /* 91c */ s32 boostMeter;  /* 0..maxBoost */
    /* 920 */ s32 initialBoostTimer;  /* +924: set by Racer_SetDriveState, 40 at a boost start, 300 for state 4; does not end the state; while it runs a collision counts as made with a boost */
    /* 924 */ s32 stateTimer;
    /* 928 */ s32 allStarEnergy;  /* 0..10000 */
    /* 92c */ u8 isBoostExtended;  /* tentative */
    /* 92d */ u8 pad_92d[0x3];
    /* 930 */ s32 allStarEnergyCooldown;
    /* 934 */ s32 prevRacePosition;
    /* 938 */ s32 heldPickup;  /* PickupKind, AllStarMove */
    /* 93c */ s32 lastFiredKind;
    /* 940 */ s32 lastFiredHoldTime;
    /* 944 */ s32 lastFiredCount;
    /* 948 */ u8 lastFiredBackwards;  /* sent to other consoles */
    /* 949 */ u8 pad_949[0x3];
    /* 94c */ s32 shieldTimer;  /* 420 */
    /* 950 */ s32 unk_950;
    /* 954 */ s32 flippedViewTimer;  /* 300 */
    /* 958 */ s32 allStarTimer;  /* 600; Amy, Alex Kidd and Opa-Opa 900 */
    /* 95c */ s32 danceTimer;  /* 600 */
    /* 960 */ s32 squashTimer;  /* 300 */
    /* 964 */ s32 smokeTimer;
    /* 968 */ s32 unk_968;
    /* 96c */ s32 unk_96c;
    /* 970 */ u8 unk_970;
    /* 971 */ u8 pad_971[0x1];
    /* 972 */ u16 unk_972;
    /* 974 */ u8 hasUsedAllStar;
    /* 975 */ u8 isHidden;
    /* 976 */ u8 pad_976[0x2];
    /* 978 */ s32 followPathTimer;
    /* 97c */ u8 isRespawning;
    /* 97d */ u8 pad_97d[0x3];
    /* 980 */ s32 respawnTimer;  /* 30 */
    /* 984 */ u8 respawnRequested;
    /* 985 */ u8 respawnForced;
    /* 986 */ u8 pad_986[0x2];
    /* 988 */ s32 flipOutTimer;
    /* 98c */ MtxFx33 flipOutRotation;
    /* 9b0 */ s32 gear;
    /* 9b4 */ fx32 engineRevs;
    /* 9b8 */ s32 boostedLineCrossings;  /* challenge 30 */
    /* 9bc */ u8 hasCollided;
    /* 9bd */ u8 hasFallen;
    /* 9be */ u8 wasLastAfterLap1;
    /* 9bf */ u8 ledLastTwoLaps;
    /* 9c0 */ Racer *lastRammer;
    /* 9c4 */ s32 lastRamTime;
    /* 9c8 */ s32 rivalHits;
    /* 9cc */ s32 allStarHits;  /* racers hit in one all-star move; challenge 32 at 3; reset when a move starts */
    /* 9d0 */ s32 unk_9d0;  /* set to 0 only */
    /* 9d4 */ s32 unk_9d4;
    /* 9d8 */ s32 lappedRacerFrames;  /* tentative */
    /* 9dc */ MtxFx33 visualRot;
    /* a00 */ VecFx32 leanPos;
    /* a0c */ MtxFx33 leanRot;
    /* a30 */ MtxFx33 slideRot;
    /* a54 */ fx32 leanAngle;
    /* a58 */ fx32 wheelieAngle;
    /* a5c */ s32 wheelieTime;
    /* a60 */ VecFx32 velocity;
    /* a6c */ VecFx32 acceleration;
    /* a78 */ u8 isReversing;
    /* a79 */ u8 pad_a79[0x3];
    /* a7c */ fx32 hoverHeight;
    /* a80 */ Random random;  /* size 18 */
    /* a98 */ s32 lapTime;
    /* a9c */ s32 lapStart;
    /* aa0 */ s32 bestLap;
    /* aa4 */ s32 timeToBeat;
    /* aa8 */ s32 raceTime;
    /* aac */ s32 netTimeOffset;
    /* ab0 */ s32 unk_ab0[2];  /* only ever set to 0 */
    /* ab8 */ s32 unk_ab8[2];  /* copy of unk_ab0 at the best lap; sent in RacerFinishState */
    /* ac0 */ s32 completedLaps;  /* 1 or -1 */
    /* ac4 */ s32 lapDirection;
    /* ac8 */ s32 wrongWayFrames;
    /* acc */ u8 isFinished;
    /* acd */ u8 hasPassed;
    /* ace */ u8 isEliminated;
    /* acf */ u8 crossedLineOffTrack;
    /* ad0 */ s32 jumpState;
    /* ad4 */ VecFx32 jumpTarget;
    /* ae0 */ fx32 jumpDistance;
    /* ae4 */ SafePoint safePoints[5];
    /* b48 */ s32 safePointIndex;
    /* b4c */ fx32 yawRate;
    /* b50 */ s32 pathNode;
    /* b54 */ fx32 pathFraction;
    /* b58 */ s32 racePosition;
    /* b5c */ fx32 lateralOffset;
    /* b60 */ u8 unk_b60;
    /* b61 */ u8 useSurfaceGravity;
    /* b62 */ u8 useWorldGravity;
    /* b63 */ u8 pad_b63[0x1];
    /* b64 */ u32 engineMaxCue;  /* StringKey of "<name>_Max", ... */
    /* b68 */ u32 engineMinCue;
    /* b6c */ u32 skidCue;
    /* b70 */ u8 surfaceSoundOn;
    /* b71 */ u8 pad_b71[0x3];
    /* b74 */ s32 surfaceSound;
    /* b78 */ s32 engineCueState;
    /* b7c */ u8 engineStartRequest;
    /* b7d */ u8 engineStopRequest;
    /* b7e */ u8 driftCuePlaying;
    /* b7f */ u8 pad_b7f[0x1];
    /* b80 */ fx32 pitchBase;
    /* b84 */ fx32 pitchRange;
    /* b88 */ fx32 pitch;
    /* b8c */ fx32 unk_b8c;
    /* b90 */ s32 positionVoiceCooldown;  /* 300 360 */
    /* b94 */ s32 attackVoiceCooldown;
    /* b98 */ u8 voiceCounts[VOICE_GROUP_COUNT];
    /* b9f */ u8 pad_b9f[0x1];
    /* ba0 */ s32 netPlayer;
    /* ba4 */ u8 isResultSent;  /* by Race_SendRacerResult */
    /* ba5 */ u8 isDisconnected;
    /* ba6 */ u8 pad_ba6[0x2];
    /* ba8 */ VecFx32 netVelocity;
    /* bb4 */ MtxFx33 netTurn;
    /* bd8 */ s32 netRespawnFlagTimer;
    /* bdc */ Model *ghostModels[2];
    /* be4 */ GhostTrack recordTrack;
    /* bec */ GhostTrack playTrack;
    /* bf4 */ VecFx32 ghostPos;
    /* c00 */ MtxFx33 ghostRot;
    /* c24 */ u8 isRecordingGhost;
    /* c25 */ u8 isPlayingGhost;
    /* c26 */ u8 pad_c26[0x2];
    /* c28 */ MinimapItem *ghostMinimapItems[2];
    /* c30 */ ModelAnim *ghostAnims[2];
    /* c38 */ s32 ghostCharacter;
    /* c3c */ u8 areGhostModelsSwapped;
    /* c3d */ u8 pad_c3d[0x3];
    /* c40 */ VecFx32 smoothedUp;
    /* c4c */ Model *allStarModel;
    /* c50 */ u8 isAllStarModelShown;
    /* c51 */ u8 hasAllStarModel;
    /* c52 */ u8 ownsAllStarTexture;
    /* c53 */ u8 pad_c53[0x1];
    /* c54 */ fx32 lodBias;
    /* c58 */ u8 tripleShotSlot;
    /* c59 */ u8 pad_c59[0x3];
    /* c5c */ TripleShotHits tripleShotHits[2];
    /* c6c */ u8 canDrift;  /* set per mode and mission */
    /* c6d */ u8 canUsePickups;
    /* c6e */ u8 canBoost[3];
    /* c71 */ u8 canDoTricks;
    /* c72 */ u8 canLookBehind;
};

struct RacerAnimator {
    /* 000 */ struct { NameHash key; ModelAnim *anim; } anims[RACER_ANIM_COUNT];
    /* 100 */ Racer *racer;
    /* 104 */ s32 priority;  /* of the current animation */
    /* 108 */ s32 current;  /* RacerAnim */
    /* 10c */ s32 base;  /* looped animation to return to */
    /* 110 */ s32 isEnabled;  /* false when the package has no STARTIDLE animation */
    /* 114 */ s32 allStarState;  /* AllStarAnimState */
    /* 118 */ u8 usesSharedBuffers;
    /* 119 */ u8 ownsSharedBuffers;
    /* 11a */ u8 isReleasePending;
    /* 11b */ u8 isDancing;
};

struct ResultsPanelEntry {
    /* 000 */ Racer *racer;
    /* 004 */ s32 character;  /* Racer+83c */
    /* 008 */ s32 raceTime;  /* Racer+aa8, sort key */
    /* 00c */ u8 isFinished;  /* Racer+acc */
};

struct ResultsPanel {
    /* 000 */ void *unk_0;
    /* 004 */ u8 pad_4[0xc];
    /* 010 */ LapTimesPanel *lapTimes;  /* 00 Drawable base, 10 bytes only in game modes 0, 1 and 12 */
    /* 014 */ ResultsPanelEntry entries[6];
    /* 074 */ ResultsPanelEntry *sorted[6];
    /* 08c */ u8 finishedFlags[6];
    /* 092 */ u8 isListVisible;
    /* 093 */ u8 pad_93[0x5];
    /* 098 */ s32 unk_98;
    /* 09c */ s32 state;  /* ResultsPanelState */
    /* 0a0 */ s32 frames;
    /* 0a4 */ s32 nextStep;  /* 1 = run the same race again */
    /* 0a8 */ s32 unk_a8;
    /* 0ac */ s32 unk_ac;
    /* 0b0 */ Sprite *gameOverSprite;  /* name by console language */
};

struct ScreenInfo {
    /* 000 */ NNSG2dScreenData *screenData;
};

struct TexAnim {
    /* 000 */ void *unk_0;
    /* 004 */ NameHash key;
    /* 008 */ s32 refCount;
    /* 00c */ TexAnimFile *data;
    /* 010 */ NameHash package;
    /* 014 */ NameHash name;
    /* 018 */ fx32 *rotKeys;
    /* 01c */ s32 numRotKeys;
    /* 020 */ fx32 *transKeys;
    /* 024 */ s32 numTransKeys;
    /* 028 */ fx32 *scaleKeys;
    /* 02c */ s32 numScaleKeys;
};

struct TexAnimEntry {
    /* 000 */ NameHash material;
    /* 004 */ AnimTrack rot;
    /* 00c */ AnimTrack transX;
    /* 014 */ AnimTrack transY;
    /* 01c */ AnimTrack scaleX;
    /* 024 */ AnimTrack scaleY;
};

struct TexAnimFile {
    /* 000 */ u32 unk_00;
    /* 004 */ s32 unk_04;
    /* 008 */ s32 numEntries;
    /* 00c */ TexAnimEntry entries[1];  /* key tables follow */
};

struct TextureSlot {
    /* 000 */ NameHash name;  /* 1 = empty (TextureSlot_ctor) */
    /* 004 */ u32 texParam;  /* (size >> 4) << 16 | low half of TEXIMAGE_PARAM */
    /* 008 */ u32 plttParam;  /* (palette size >> 3) << 16 | palette address >> 3 */
};

struct Trail {
    /* 000 */ Drawable base;
    /* 010 */ Entity *target;  /* object it follows: position +4, rotation +10 */
    /* 014 */ VecFx32 points[TRAIL_POINT_COUNT];  /* world places >> 10 */
    /* 194 */ VecFx32 offset;  /* from the target, in its own axes */
    /* 1a0 */ s32 length;  /* number of points drawn (31 for the all-star trails) */
    /* 1a4 */ s32 head;  /* index of the newest point in the ring */
    /* 1a8 */ s32 frameCounter;  /* a new point is stored every 4th frame */
    /* 1ac */ u16 colour;  /* RGB555 */
    /* 1ae */ u8 pad_1ae[0x2];
    /* 1b0 */ void *texture;  /* "trail" from CommonEffects */
};

struct Trap {
    /* 000 */ Entity base;
    /* 050 */ TrackRay groundRay;  /* cast down, length 50.0 */
    /* 0c8 */ fx32 radius;
    /* 0cc */ VecFx32 homePosition;
    /* 0d8 */ MtxFx33 homeRotation;
    /* 0fc */ VecFx32 direction;
    /* 108 */ fx32 speed;  /* units per frame; for an obstacle +1.0 or -1.0, the direction of the swing */
    /* 10c */ s32 timer;  /* +10c frames to the next change; an obstacle turns back every 220 */
    /* 110 */ fx32 angle;
    /* 114 */ fx32 targetAngle;
    /* 118 */ fx32 turnSpeed;
    /* 11c */ u8 forceRayQuery;
    /* 11d */ u8 pad_11d[0x3];
    /* 120 */ s32 enemyState;  /* TrapEnemyState */
    /* 124 */ s32 unk_124;  /* +124 -1 */
    /* 128 */ s32 shotCooldown;  /* 300 */
    /* 12c */ s32 popupDelay;  /* 200 */
    /* 130 */ fx32 height;
    /* 134 */ fx32 verticalSpeed;
    /* 138 */ s32 type;  /* TrapType, property "Type" */
    /* 13c */ s32 kind;  /* TrapKind, property "GimmickType" */
    /* 140 */ ModelAnim *idleAnim;  /* ; attack is the walk of an enemy and the jump of the robot */
    /* 144 */ ModelAnim *attackAnim;
    /* 148 */ ModelAnim *destroyedAnim;
    /* 14c */ Prop *explosion;  /* "eggexp" or "splat" */
    /* 150 */ u8 canHit;
    /* 151 */ u8 destroyed;
    /* 152 */ u8 racerInside;
    /* 153 */ u8 pad_153[0x1];
    /* 154 */ s32 respawnFrames;  /* 360 */
};

struct UiFileBuffer {
    /* 000 */ u8 pad_0[0x4];
    /* 004 */ void *data;  /* 00 */
    /* 008 */ u32 size;
    /* 00c */ void *request;  /* always 0, passed to the empty async hooks 02060f98/02060f9c */
};

struct UiKeyframeBank {
    /* 000 */ s32 count;
    /* 004 */ UiKeyframeTrack *tracks;  /* sorted by key; the word behind the count of the KFRM block */
};

struct UiKeyframeTrack {
    /* 000 */ StringKey key;  /* same key as the object in most files */
    /* 004 */ void *keyframes;  /* UiKeyframe, UiGouraudKeyframe or UiParticleKeyframe array, sorted by frame */
    /* 008 */ u16 count;
    /* 00a */ u16 type;  /* UiKeyframeTrackType */
    /* 00c */ fx32 width;  /* unscaled size of the object as a fraction of the screen */
    /* 010 */ fx32 height;
};

struct UiObjectDef {
    /* 000 */ StringKey key;
    /* 004 */ u32 type;  /* UiObjectType */
    /* 008 */ void *params;  /* UiGroupDef, UiGouraudRectDef ... */
    /* 00c */ UiPackage *package;  /* written when the block is loaded */
};

struct UiObjectDefBlock {
    /* 000 */ UiObjectDefBlock *next;
    /* 004 */ UiObjectDefBlock *prev;
    /* 008 */ s32 count;
    /* 00c */ UiObjectDef defs[1];  /* sorted by key */
};

struct UiObjectDefList {
    /* 000 */ UiObjectDefBlock *head;  /* newest block first: a language block hides the common one */
    /* 004 */ UiObjectDefBlock *tail;
};

struct UiStringTable {
    /* 000 */ UiStringBlock *head;  /* 04 */
    /* 004 */ UiStringBlock *tail;
};

struct UiPackage {
    /* 000 */ u8 isRegistered;  /* blocks registered, UiPackageManager_FinishLoad then only waits for the queue */
    /* 001 */ u8 hasBlocks;  /* set after registering; Unload only unregisters when set */
    /* 002 */ u8 pad_2[2];
    /* 004 */ UiFileBuffer dat;  /* <dir>.dat, LZ */
    /* 014 */ u8 pad_14[0x8];
    /* 01c */ UiFileBuffer gpu;  /* never loaded; no .gpu file exists in the game */
    /* 02c */ u8 pad_2c[0x8];
    /* 034 */ UiFileBuffer langRel;
    /* 044 */ u8 pad_44[0x8];
    /* 04c */ char gpuPath [0x12c];
    /* 178 */ char langGpuPath [0x12c];
    /* 2a4 */ UiStringTable strings;
    /* 2ac */ UiKeyframeBank keyframes;  /* {count, tracks*} */
    /* 2b4 */ UiObjectDefList objects;  /* {head, tail} */
};

struct UiStringBlock {
    /* 000 */ UiStringBlock *next;
    /* 004 */ UiStringBlock *prev;
    /* 008 */ s32 count;
    /* 00c */ struct { u32 key; const char *text; } entries[];
};

struct G_02019350 {
    u8 pad0[0x174];
    u8 f174[0xb18 - 0x174];
    s32 fb18;
    u8 padb1c[0xb94 - 0xb1c];
    s32 fb94;
    u8 padb98[0xbcd - 0xb98];
    u8 fbcd;
};

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

extern G_02019350 *gGameData;
extern Race *gRace;
extern Racer *gRacers[];
extern s32 gDebugForcedPickup;
extern Random data_0211514c;
extern u8 sPickupFrequency[18][6];
extern void *gAudioManager;
void AudioManager_PlayEffect3D(void *, u32, VecFx32 *);
void Racer_SetPickup(Racer *, s32, s32);
void Racer_ShowPickupEffect(Racer *, VecFx32 *);
void SaveData_IncrementU32(void *, void *);

#pragma thumb on
static inline BOOL IsIdle_02019350(RacerAnimator *c)
{
    BOOL ret = TRUE;
    if (c->allStarState != 0 && c->allStarState != 3) {
        ret = FALSE;
    }
    return ret;
}

void Pickup_Collect(Pickup *src, Racer *r)
{
    VecFx32 rp;
    VecFx32 sp;
    s32 force = 0;
    G_02019350 *g = gGameData;
    s32 res;

    if (g->fb18 == 1 && g->fbcd == 0 && r->allStarEnergy == 10000 && gDebugForcedPickup != 0x12) {
        BOOL found = FALSE;
        s32 i;
        s32 n = gRace->racerCount;
        for (i = 0; i < n; i++) {
            Racer *p = gRacers[i];
            if (p->heldPickup == 0x12 || p->allStarTimer > 0 || !IsIdle_02019350(p->animator)) {
                found = TRUE;
                break;
            }
        }
        if (!found) {
            force = 1;
        }
    }
    res = g->fb94;
    if (res == 0) {
        if (force) {
            res = 0x12;
        } else {
            s32 col = r->racePosition - 1;
            s32 v;
            s32 acc;
            s32 i;
            if (col < 0) {
                col = 0;
            }
            {
                u32 max;
                data_0211514c.x = data_0211514c.mul * data_0211514c.x + data_0211514c.add;
                max = sPickupFrequency[0][col];
                if (max == 0) {
                    v = data_0211514c.x >> 32;
                } else {
                    v = ((data_0211514c.x >> 32) * max) >> 32;
                }
            }
            acc = 0;
            for (i = 1; i < 18; i++) {
                res = i;
                acc += sPickupFrequency[i][col];
                if (acc > v) {
                    break;
                }
            }
        }
    }
    if (r->controllerType == 0 && gDebugForcedPickup != 0) {
        res = gDebugForcedPickup;
    }
    rp.x = r->base.pos.x;
    rp.y = r->base.pos.y;
    rp.z = r->base.pos.z;
    AudioManager_PlayEffect3D(gAudioManager, 0x675abf8e, &rp);
    Racer_SetPickup(r, res, 0);
    sp.x = src->base.position.x;
    sp.y = src->base.position.y;
    sp.z = src->base.position.z;
    Racer_ShowPickupEffect(r, &sp);
    if (r->controllerType == 0) {
        SaveData_IncrementU32(gGameData->f174, (u8 *)((u32)gGameData->f174 + 0xe0));
    }
}
#pragma thumb reset
