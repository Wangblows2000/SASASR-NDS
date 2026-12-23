// cc: dsi/1.2
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"

typedef struct AnimPlayer AnimPlayer;
typedef struct AnimSlot AnimSlot;
typedef struct AnimTrack AnimTrack;
typedef struct Camera Camera;
typedef struct CameraManager CameraManager;
typedef struct CameraView CameraView;
typedef struct CellInfo CellInfo;
typedef struct CharInfo CharInfo;
typedef struct Dbg_01ffb00c Dbg_01ffb00c;
typedef struct Drawable Drawable;
typedef struct Ent_01ffb00c Ent_01ffb00c;
typedef struct Entity Entity;
typedef struct Entity_vtbl Entity_vtbl;
typedef struct Game_01ffb00c Game_01ffb00c;
typedef struct Gear_01ffb00c Gear_01ffb00c;
typedef struct GhostNode GhostNode;
typedef struct GhostTrack GhostTrack;
typedef struct MinimapItem MinimapItem;
typedef struct Model Model;
typedef struct ModelAnim ModelAnim;
typedef struct ModelAnimFile ModelAnimFile;
typedef struct ModelAnimJoint ModelAnimJoint;
typedef struct ModelAnimState ModelAnimState;
typedef struct ModelData ModelData;
typedef struct ModelGeometry ModelGeometry;
typedef struct ModelLod ModelLod;
typedef struct ModelMaterial ModelMaterial;
typedef struct Mtx33_01ffb00c Mtx33_01ffb00c;
typedef union MtxFx33 MtxFx33;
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
typedef struct NNSG2dVRamLocation NNSG2dVRamLocation;
typedef struct NNSG2dVramTransferData NNSG2dVramTransferData;
typedef struct NameHash NameHash;
typedef struct PaletteInfo PaletteInfo;
typedef struct Prm_01ffb00c Prm_01ffb00c;
typedef struct Prop Prop;
typedef struct Racer Racer;
typedef struct RacerAnimator RacerAnimator;
typedef struct RacerController RacerController;
typedef struct RacerCounters RacerCounters;
typedef struct RacerSoundSource RacerSoundSource;
typedef struct Random Random;
typedef struct RayHit RayHit;
typedef struct SafePoint SafePoint;
typedef struct Sprite Sprite;
typedef struct Tab_01ffb00c Tab_01ffb00c;
typedef struct TexAnim TexAnim;
typedef struct TexAnimEntry TexAnimEntry;
typedef struct TexAnimFile TexAnimFile;
typedef struct TexAnimState TexAnimState;
typedef struct TextureSlot TextureSlot;
typedef struct TrackRay TrackRay;
typedef struct Trail Trail;
typedef struct Trap Trap;
typedef struct TripleShotHits TripleShotHits;
typedef struct VecFx32 VecFx32;
typedef struct VecS_01ffb00c VecS_01ffb00c;
typedef struct Vehicle Vehicle;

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

typedef u32 ScreenMask;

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

struct MinimapItem {
    /* 000 */ u8 isActive;
    /* 001 */ u8 pad_1[0x3];
    /* 004 */ s32 type;  /* MinimapItemType */
    /* 008 */ const char *spriteName;  /* loaded from "Sprites/MapIcons/%s" */
    /* 00c */ void *owner;  /* object that gives the position */
    /* 010 */ Sprite *sprite;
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

struct NNSG2dVramTransferData {
    /* 000 */ u32 szByteMax;
    /* 004 */ NNSG2dCellVramTransferData *pCellTransferDataArray;  /* offset from this struct */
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

/* The casts in the constructor keep the vector temporaries in memory. */
struct VecS_01ffb00c { s16 x, y, z; };

struct Mtx33_01ffb00c { fx32 m[9]; };

struct Gear_01ffb00c { fx32 v[6]; };

struct Ent_01ffb00c { u8 pad0[0x24]; u8 f24; u8 pad25[3]; };

struct Tab_01ffb00c { s32 cur; s32 n; s32 f8; Ent_01ffb00c *tab; };

struct Prm_01ffb00c { u8 pad0[0x6c]; fx32 f6c; };

struct Game_01ffb00c {
    u8 pad0[0x48];
    CameraManager *f48;
    u8 pad4c[0x77c - 0x4c];
    s32 f77c;
};

struct Dbg_01ffb00c {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
};

struct Vec_01ffb00c {
    fx32 x, y, z;
    Vec_01ffb00c() {}
    Vec_01ffb00c(fx32 ax, fx32 ay, fx32 az)
    {
        ((fx32 *)this)[0] = ax;
        ((fx32 *)this)[1] = ay;
        ((fx32 *)this)[2] = az;
    }
    Vec_01ffb00c(const VecS_01ffb00c &o) : x(o.x), y(o.y), z(o.z) {}
    Vec_01ffb00c(const Vec_01ffb00c &o)
    {
        ((fx32 *)this)[0] = o.x;
        ((fx32 *)this)[1] = o.y;
        ((fx32 *)this)[2] = o.z;
    }
    Vec_01ffb00c &operator=(const Vec_01ffb00c &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

struct Fx_01ffb00c {
    fx32 v;
    Fx_01ffb00c() {}
    Fx_01ffb00c(fx32 a) : v(a) {}
    Fx_01ffb00c(const Fx_01ffb00c &o) : v(o.v) {}
};

typedef struct {
    Vec_01ffb00c pos;
    u8 padc[0x12 - 0xc];
    VecS_01ffb00c up;
    u8 pad18[2];
    u16 fa : 5;
    u16 flags : 4;
    u16 fb : 7;
    u8 pad1c[0x20 - 0x1c];
} Node_01ffb00c_Racer_UpdateDriving;

typedef struct { Node_01ffb00c_Racer_UpdateDriving *nodes; } Path_01ffb00c_Racer_UpdateDriving;
typedef struct { u8 pad0[0x2658]; Path_01ffb00c_Racer_UpdateDriving *path; } World_01ffb00c_Racer_UpdateDriving;

struct Fxo_01ffb00c {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34();
    virtual void v38(bool on);
};

typedef struct {
    u8 pad0[0x4 - 0x0];
    Vec_01ffb00c pos;
    Vec_01ffb00c right;
    Vec_01ffb00c up;
    Vec_01ffb00c dir;
    Vec_01ffb00c scl;
    u8 pad40[0x50 - 0x40];
    Vec_01ffb00c f50;
    u8 pad5c[0xd8 - 0x5c];
    Vec_01ffb00c right2;
    Vec_01ffb00c up2;
    Vec_01ffb00c dir2;
    u8 padfc[0x120 - 0xfc];
    u8 f120;
    u8 pad121[0x124 - 0x121];
    s32 f124;
    u8 pad128[0x13c - 0x128];
    s32 f13c;
    u8 pad140[0x1cc - 0x140];
    u8 f1cc;
    u8 pad1cd[0x1dc - 0x1cd];
    fx32 f1dc;
    u8 pad1e0[0x660 - 0x1e0];
    u8 f660;
    u8 f661;
    u8 pad662[0x664 - 0x662];
    s32 f664;
    u8 pad668[0x6a0 - 0x668];
    Prm_01ffb00c *f6a0;
    u8 pad6a4[0x6a8 - 0x6a4];
    fx32 f6a8;
    fx32 f6ac;
    fx32 f6b0;
    fx32 f6b4;
    fx32 f6b8;
    fx32 f6bc;
    fx32 f6c0;
    fx32 f6c4;
    fx32 f6c8;
    fx32 f6cc;
    fx32 f6d0;
    fx32 f6d4;
    u8 pad6d8[0x6e0 - 0x6d8];
    fx32 f6e0;
    fx32 f6e4;
    fx32 f6e8;
    u8 pad6ec[0x6f0 - 0x6ec];
    fx32 f6f0;
    fx32 f6f4;
    fx32 f6f8;
    u8 pad6fc[0x704 - 0x6fc];
    fx32 f704;
    fx32 f708;
    fx32 f70c;
    fx32 f710;
    fx32 f714;
    fx32 f718;
    u8 pad71c[0x720 - 0x71c];
    s32 f720;
    s32 f724;
    s32 f728;
    s32 f72c;
    u8 pad730[0x748 - 0x730];
    s32 f748;
    u8 pad74c[0x764 - 0x74c];
    RacerAnimator *f764;
    u8 pad768[0x7a0 - 0x768];
    Fxo_01ffb00c *f7a0;
    u8 pad7a4[0x7fc - 0x7a4];
    s32 f7fc;
    fx32 f800;
    u8 pad804[0x814 - 0x804];
    s32 f814;
    u8 pad818[0x81c - 0x818];
    s32 f81c;
    u8 pad820[0x834 - 0x820];
    s32 f834;
    s32 f838;
    u8 pad83c[0x840 - 0x83c];
    fx32 f840;
    u8 f844;
    u8 f845;
    u8 f846;
    u8 pad847[0x854 - 0x847];
    fx32 f854;
    u8 f858;
    u8 f859;
    u8 f85a;
    u8 pad85b[0x85c - 0x85b];
    s32 f85c;
    s32 f860;
    u8 f864;
    u8 f865;
    u8 pad866[0x86c - 0x866];
    fx32 f86c;
    u8 pad870[0x8ac - 0x870];
    s32 f8ac;
    Vec_01ffb00c f8b0;
    fx32 f8bc;
    u8 f8c0;
    u8 pad8c1[0x8c4 - 0x8c1];
    fx32 f8c4;
    fx32 f8c8;
    fx32 f8cc;
    fx32 f8d0;
    Vec_01ffb00c f8d4;
    s32 f8e0;
    u8 pad8e4[0x908 - 0x8e4];
    s32 f908;
    s32 f90c;
    u8 pad910[0x91c - 0x910];
    s32 f91c;
    u8 pad920[0x938 - 0x920];
    s32 f938;
    u8 pad93c[0x958 - 0x93c];
    s32 f958;
    s32 f95c;
    s32 f960;
    u8 pad964[0x984 - 0x964];
    u8 f984;
    u8 pad985[0x9b0 - 0x985];
    s32 f9b0;
    fx32 f9b4;
    u8 pad9b8[0xa5c - 0x9b8];
    s32 fa5c;
    Vec_01ffb00c fa60;
    u8 pada6c[0xa78 - 0xa6c];
    u8 fa78;
    u8 pada79[0xad0 - 0xa79];
    s32 fad0;
    Vec_01ffb00c fad4;
    fx32 fae0;
    u8 padae4[0xb4c - 0xae4];
    fx32 fb4c;
    s32 fb50;
    u8 padb54[0xb60 - 0xb54];
    u8 fb60;
    u8 fb61;
    u8 fb62;
    u8 padb63[0xb7e - 0xb63];
    u8 fb7e;
    u8 padb7f[0xc6e - 0xb7f];
    u8 fc6e;
    u8 fc6f;
    u8 fc70;
} Kart_01ffb00c_Racer_UpdateDriving;

extern "C" {
extern World_01ffb00c_Racer_UpdateDriving *gTrack;
extern Tab_01ffb00c *gTrackTable;
extern Game_01ffb00c *gRace;
extern Dbg_01ffb00c sRacerShared;
/* Table of fx32 tuning values. The u8 type keeps the read of entry 0 from
 * moving ahead of stores to stack temporaries. */
extern u8 data_02105d50;
extern const Gear_01ffb00c kGearBaseRevs;
extern const s16 FX_SinCosTable_[];
extern u32 data_01ffff24;
extern u32 data_01ffff28;
extern u32 data_01ffff2c;
extern u32 data_01ffff30;
extern fx32 sMinPowerScale;
extern fx32 sRevLimitStart;

s32 Track_GetNextPathNode(World_01ffb00c_Racer_UpdateDriving *w, s32 i);
void VEC_Normalize(const Vec_01ffb00c *a, Vec_01ffb00c *b);
fx32 VEC_DotProduct(const Vec_01ffb00c *a, const Vec_01ffb00c *b);
fx32 VEC_Mag(const Vec_01ffb00c *a);
fx32 FX_Mul(fx32 a, fx32 b);
fx32 FX_Div(fx32 a, fx32 b);
fx32 FX_Inv(fx32 a);
u16 FX_AcosIdx(fx32 x);
void MTX_RotAxis33(Mtx33_01ffb00c *m, const Vec_01ffb00c *axis, fx32 s, fx32 c);
void MTX_MultVec33(const Vec_01ffb00c *v, const Mtx33_01ffb00c *m, Vec_01ffb00c *out);
void Mtx33_Mul(const Mtx33_01ffb00c *a, const Mtx33_01ffb00c *b, Mtx33_01ffb00c *out);
void Rumble_PlayDriftStart(void);
void STAudio_Play(u32 id, s32 a, s32 b);
void STAudio_Stop(u32 id);
void Racer_SetDriveState(Kart_01ffb00c_Racer_UpdateDriving *o, s32 v);
void Pickup_GetTopSpeedScale(fx32 *out, int id);
void RacerAnimator_PlayJumpTakeOff(RacerAnimator *p);
void RacerAnimator_PlayGo(RacerAnimator *p);
void Racer_UpdateDriving(Kart_01ffb00c_Racer_UpdateDriving *o, Vec_01ffb00c *out, Mtx33_01ffb00c *mtx);
}

#define K_01ffb00c(o) (((fx32 *)&data_02105d50)[(o) / 4])
#define ABS_01ffb00c(a) ((a) < 0 ? -(a) : (a))
#define MAX_01ffb00c(a, b) ((a) >= (b) ? (a) : (b))

static inline fx32 FxMul_01ffb00c(fx32 a, fx32 b)
{
    return (fx32)(((s64)a * b + 0x800LL) >> 12);
}

/* |a| on a class type: the result is selected by address. */
static inline Fx_01ffb00c Neg_01ffb00c(const Fx_01ffb00c &a) { return Fx_01ffb00c(-a.v); }
#define FX_01ffb00c(a) (*(Fx_01ffb00c *)&(a))
static inline bool operator>(const Fx_01ffb00c &a, const Fx_01ffb00c &b) { return a.v > b.v; }
static inline bool operator<(const Fx_01ffb00c &a, const Fx_01ffb00c &b) { return a.v < b.v; }
static inline bool operator>=(const Fx_01ffb00c &a, const Fx_01ffb00c &b) { return a.v >= b.v; }
static inline bool operator<=(const Fx_01ffb00c &a, const Fx_01ffb00c &b) { return a.v <= b.v; }
static inline Fx_01ffb00c operator-(const Fx_01ffb00c &a) { return Fx_01ffb00c(-a.v); }
static inline Fx_01ffb00c operator*(const Fx_01ffb00c &a, const Fx_01ffb00c &b) { return Fx_01ffb00c(a.v * b.v); }
static inline bool operator==(const Fx_01ffb00c &a, const Fx_01ffb00c &b) { return a.v == b.v; }
static inline bool SameSignF_01ffb00c(const Fx_01ffb00c &a, const Fx_01ffb00c &b) { return (a.v & 0x80000000) == (b.v & 0x80000000); }
static inline fx32 AbsF_01ffb00c(Fx_01ffb00c &a, const Fx_01ffb00c &z)
{
    return (a < z ? -a : a).v;
}
static inline fx32 WithSign_01ffb00c(fx32 x, Fx_01ffb00c &a)
{
    return (x > K_01ffb00c(0xc) ? a : Neg_01ffb00c(a)).v;
}
static inline Fx_01ffb00c Abs_01ffb00c(const Fx_01ffb00c &a, const Fx_01ffb00c &z) { return a < z ? -a : a; }
#define ABSZ_01ffb00c(a, z) AbsF_01ffb00c(FX_01ffb00c(a), z)
static inline bool Gt_01ffb00c(fx32 a, fx32 b) { return a > b; }

static inline fx32 DegToRad_01ffb00c(fx32 a) { return (fx32)(((s64)a * 0x477d1a9LL + 0x80000000LL) >> 32); }
static inline fx32 TopScale_01ffb00c(s32 id) { fx32 v; Pickup_GetTopSpeedScale(&v, id); return v; }
static inline Vec_01ffb00c Add_01ffb00c(const Vec_01ffb00c &a, const Vec_01ffb00c &b)
{
    return Vec_01ffb00c(a.x + b.x, a.y + b.y, a.z + b.z);
}

static inline Vec_01ffb00c Sub_01ffb00c(const Vec_01ffb00c &a, const Vec_01ffb00c &b)
{
    return Vec_01ffb00c(a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline Vec_01ffb00c Neg_01ffb00c(const Vec_01ffb00c &a)
{
    return Vec_01ffb00c(-a.x, -a.y, -a.z);
}

static inline Vec_01ffb00c Scale_01ffb00c(const Vec_01ffb00c &a, fx32 s)
{
    return Vec_01ffb00c(FxMul_01ffb00c(a.x, s), FxMul_01ffb00c(a.y, s), FxMul_01ffb00c(a.z, s));
}

static inline Vec_01ffb00c ScaleR_01ffb00c(const Vec_01ffb00c &a, const fx32 &s)
{
    return Vec_01ffb00c(FxMul_01ffb00c(a.x, s), FxMul_01ffb00c(a.y, s), FxMul_01ffb00c(a.z, s));
}

static inline void AddEq_01ffb00c(Vec_01ffb00c &a, const Vec_01ffb00c &b)
{
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
}

static inline void SubEq_01ffb00c(Vec_01ffb00c &a, const Vec_01ffb00c &b)
{
    a.x -= b.x;
    a.y -= b.y;
    a.z -= b.z;
}

static inline void MulEq_01ffb00c(Vec_01ffb00c &a, fx32 s)
{
    a.x = FxMul_01ffb00c(a.x, s);
    a.y = FxMul_01ffb00c(a.y, s);
    a.z = FxMul_01ffb00c(a.z, s);
}

static inline Vec_01ffb00c Normalized_01ffb00c(const Vec_01ffb00c &a)
{
    Vec_01ffb00c n(a);
    VEC_Normalize(&n, &n);
    return Vec_01ffb00c(n);
}

static inline Vec_01ffb00c WithLen_01ffb00c(const Vec_01ffb00c &a, fx32 len)
{
    Vec_01ffb00c n(a);
    VEC_Normalize(&n, &n);
    return Vec_01ffb00c(FxMul_01ffb00c(n.x, len), FxMul_01ffb00c(n.y, len), FxMul_01ffb00c(n.z, len));
}

static inline Vec_01ffb00c Scale2_01ffb00c(const Vec_01ffb00c &a, fx32 s, fx32 t)
{
    Vec_01ffb00c r(a);
    MulEq_01ffb00c(r, s);
    return Scale_01ffb00c(r, t);
}

static inline Vec_01ffb00c ScaleC_01ffb00c(const Vec_01ffb00c &a, fx32 s)
{
    Vec_01ffb00c r(a);
    MulEq_01ffb00c(r, s);
    return Vec_01ffb00c(r);
}

static inline void AddScaled_01ffb00c(Vec_01ffb00c &a, const Vec_01ffb00c &b, fx32 s)
{
    Vec_01ffb00c r(b);
    MulEq_01ffb00c(r, s);
    AddEq_01ffb00c(a, r);
}

static inline BOOL IsTrick_01ffb00c(const RacerAnimator *p)
{
    return p->allStarState == 1 || p->allStarState == 2;
}

static inline BOOL IsNorm_01ffb00c(const RacerAnimator *p)
{
    return p->allStarState == 0 || p->allStarState == 3;
}

static inline BOOL IsAir_01ffb00c(const Kart_01ffb00c_Racer_UpdateDriving *o)
{
    return o->f814 == 2 || o->f814 == 1;
}

#define SameSign_01ffb00c(a, b) (((a) & 0x80000000) == ((b) & 0x80000000))

static inline BOOL TabFlag_01ffb00c(void)
{
    return gTrackTable->tab[gTrackTable->cur].f24;
}

static inline BOOL IsStraight_01ffb00c(const Kart_01ffb00c_Racer_UpdateDriving *o, Fx_01ffb00c &a) { return K_01ffb00c(0x1c8) == o->f840 && (a < FX_01ffb00c(K_01ffb00c(0x1c4)) ? -a : a) < Fx_01ffb00c(DegToRad_01ffb00c(o->f6f8)); }
static inline void EndDrift_01ffb00c(Kart_01ffb00c_Racer_UpdateDriving *o)
{
    o->f8cc = 0;
    o->f85a = 0;
    o->f8c0 = 0;
    o->f8d0 = 0;
}

static inline void Boost_01ffb00c(Kart_01ffb00c_Racer_UpdateDriving *o, fx32 m)
{
    s32 t;
    if (o->f854 < m)
        o->f854 = m;
    t = (m * (o->f72c / 4)) >> 12;
    if (o->f91c < t)
        o->f91c = t;
    Racer_SetDriveState(o, 1);
    if (sRacerShared.f14 != 0 && o->f814 != 2) {
        o->f91c += 2500;
        if (o->f91c > o->f72c)
            o->f91c = o->f72c;
    }
    if (o->f834 == 0)
        STAudio_Play(0xcb11cc6a, 0, 0);
}

static inline u16 RadToIdx_01ffb00c(s64 r)
{
    s64 t = r; t = t * 0x28be60db9391ULL; return (u16)((t + 0x80000000000ULL) >> 44);
}

static inline void Rot_01ffb00c(Mtx33_01ffb00c *m, const Vec_01ffb00c *axis, const fx32 &a)
{
    u16 i = RadToIdx_01ffb00c(a);
    MTX_RotAxis33(m, axis, FX_SinCosTable_[(i >> 4) * 2], FX_SinCosTable_[(i >> 4) * 2 + 1]);
}

void Racer_UpdateDriving(Kart_01ffb00c_Racer_UpdateDriving *o, Vec_01ffb00c *out, Mtx33_01ffb00c *mtx)
{
    fx32 acc;
    fx32 lim;

    if (o->fa5c != 0) {
        acc = FX_Mul(o->f6d0, K_01ffb00c(0xc8));
        lim = FX_Mul(o->f6d4, K_01ffb00c(0x4c));
    } else {
        acc = o->f6d0;
        lim = o->f6d4;
        if (o->f840 != 0 && !SameSign_01ffb00c(o->f8c8, o->f840)) {
            acc = FX_Mul(acc, FX_Div(lim - ABS_01ffb00c(o->f8c8), lim));
        }
    }
    if ((IsTrick_01ffb00c(o->f764) || o->f958 > 0 || o->f7fc != 0) && !o->fa78) {
        s32 n = o->fb50;
        n = Track_GetNextPathNode(gTrack, n);
        n = Track_GetNextPathNode(gTrack, n);
        Vec_01ffb00c d = Sub_01ffb00c(gTrack->path->nodes[n].pos, o->f50);
        fx32 c;
        VEC_Normalize(&d, &d);
        c = VEC_DotProduct(&o->right2, &d);
        if ((c < 0 || c > 0) && VEC_DotProduct(&o->dir2, &d) > 0) {
            Fx_01ffb00c v(-FxMul_01ffb00c(c, 0x2400));
            o->f800 = FX_Mul(o->f800, 0xd9a);
            o->f800 += FX_Mul(v.v, K_01ffb00c(0xf8));
            if (IsTrick_01ffb00c(o->f764) || FX_01ffb00c(K_01ffb00c(0x10)) == FX_01ffb00c(o->f840)
                || (Abs_01ffb00c(v, FX_01ffb00c(K_01ffb00c(0))) > Abs_01ffb00c(FX_01ffb00c(o->f840), FX_01ffb00c(K_01ffb00c(0x44)))
                    && SameSignF_01ffb00c(FX_01ffb00c(o->f840), v))) {
                o->f840 = o->f800;
                lim = FX_Mul(lim, 0x1800);
            }
        }
        if (!IsNorm_01ffb00c(o->f764) || o->f958 > 0) {
            o->f7fc = 0x3c;
        } else {
            o->f7fc--;
        }
        if (o->f8ac != 0) {
            o->f8ac--;
        }
    } else {
        o->f800 = 0;
    }

    if (o->f840 < K_01ffb00c(0x18)) {
        fx32 m = FX_Mul(lim, ABS_01ffb00c(o->f840));
        if (FX_01ffb00c(o->f8c8) <= m) {
            o->f8c8 += acc;
        } else {
            o->f8c8 = FX_Mul(o->f8c8, o->f6e0);
        }
        if (o->f8c8 > lim) {
            o->f8c8 = lim;
        }
    } else if (o->f840 > K_01ffb00c(4)) {
        fx32 m = FX_Mul(-lim, ABS_01ffb00c(o->f840));
        if (FX_01ffb00c(o->f8c8) >= m) {
            o->f8c8 -= acc;
        } else {
            o->f8c8 = FX_Mul(o->f8c8, o->f6e0);
        }
        if (o->f8c8 < -lim) {
            o->f8c8 = -lim;
        }
    } else {
        Fx_01ffb00c t(ABS_01ffb00c(o->f8c8) - K_01ffb00c(0xe4));
        if (t.v < K_01ffb00c(0x1c0)) {
            t.v = 0;
        }
        o->f8c8 = WithSign_01ffb00c(o->f8c8, t);
    }

    Fx_01ffb00c steer(0);
    if ((o->f908 != 0 || o->f90c != 0) && !TabFlag_01ffb00c()) {
        steer.v = VEC_DotProduct(&o->right, &o->f8d4);
        steer.v = FX_Mul(steer.v, 0x133);
        if (AbsF_01ffb00c(steer, FX_01ffb00c(K_01ffb00c(0x1f0))) < K_01ffb00c(0x1e8)) {
            o->f90c = 0;
        }
        if (steer > 0x8f) {
            steer.v = 0x8f;
        } else if (steer < -0x8f) {
            steer.v = -0x8f;
        }
        if (o->f90c != 0) {
            o->f90c--;
        }
        if (o->f840 != 0 && o->f908 == 0 && SameSign_01ffb00c(steer.v, o->f840)) {
            steer.v = 0;
        }
    }
    if (ABS_01ffb00c(o->f8c4) < K_01ffb00c(0x1e4)) {
        o->f8c8 = FX_Mul(o->f8c8, ABS_01ffb00c(o->f8c4));
    }

    if (o->f120) {
        o->fad0 = 0;
        if (o->f846 && o->f840 != 0
            && Gt_01ffb00c(ABSZ_01ffb00c(o->f8c8, FX_01ffb00c(K_01ffb00c(0x1e0))), FX_Mul(lim, K_01ffb00c(0x1dc)))
            && !o->f85a && !o->fa78 && o->f7fc == 0) {
            o->f8cc = 0;
            o->f85a = 1;
            o->f8c0 = 1;
            o->f860 = 0x2d;
            if (VEC_DotProduct(&o->fa60, &o->f8d4) < 0 && !TabFlag_01ffb00c()) {
                o->f864 = 1;
            } else {
                o->f864 = 0;
            }
            if (o->f840 > K_01ffb00c(0x1d4)) {
                o->f865 = 1;
            } else {
                o->f865 = 0;
            }
            if (gRace->f48->target == (Entity *)o) {
                Rumble_PlayDriftStart();
            }
            if (o->f834 == 0) {
                STAudio_Play(0x3ee668be, 0, 0);
                o->fb7e = 1;
            }
        }

        Vec_01ffb00c vel(o->fa60);
        Vec_01ffb00c fwd(o->dir2);
        Vec_01ffb00c up(o->up2);
        Vec_01ffb00c rt(o->right2);

        if (o->f85a) {
            if ((gTrack->path->nodes[o->fb50].flags & 3) || TabFlag_01ffb00c()) {
                o->f860 = 0x3c;
            } else if (o->f860 != 0) {
                o->f860--;
            }
            fx32 c = VEC_DotProduct(&Vec_01ffb00c(gTrack->path->nodes[o->f8e0].up), &o->dir);
            c = c < K_01ffb00c(0x1d0) ? -0x1000 : c > K_01ffb00c(0x1cc) ? 0x1000 : c;
            Fx_01ffb00c ang((fx32)(((u64)0x6487f * (u32)FX_AcosIdx(c) + 0x80000ULL) >> 20) - 0x1922);
            Vec_01ffb00c dir;
            if ((o->f834 != 1 && (gTrack->path->nodes[o->fb50].flags & 8)) || TabFlag_01ffb00c()) {
                dir = Normalized_01ffb00c(o->fa60);
            } else {
                dir = o->f8d4;
            }
            if (o->f864) {
                dir = Neg_01ffb00c(dir);
            }
            if (IsStraight_01ffb00c(o, ang)) {
                if (o->f8cc >= K_01ffb00c(0xb0)) {
                    o->f8cc += o->f6e4;
                } else {
                    o->f8cc -= o->f6e4;
                }
            } else if (o->f840 < K_01ffb00c(0xac)) {
                o->f8cc += o->f6e4;
            } else if (o->f840 > K_01ffb00c(0xa8)) {
                o->f8cc -= o->f6e4;
            }
            if (o->f8cc > o->f6e8) {
                o->f8cc = o->f6e8;
            }
            if (o->f8cc < -o->f6e8) {
                o->f8cc = -o->f6e8;
            }
            if (o->f814 != 1) {
                fx32 k = o->f6f4;
                dir = Add_01ffb00c(Scale_01ffb00c(dir, 0x1000 - k), Scale_01ffb00c(fwd, k));
                AddEq_01ffb00c(dir, ScaleR_01ffb00c(Scale_01ffb00c(gTrack->path->nodes[o->f8e0].up,
                    VEC_DotProduct(&rt, &Normalized_01ffb00c(o->fa60))), K_01ffb00c(0x1ac)));
            }
            Vec_01ffb00c t = WithLen_01ffb00c(*(Vec_01ffb00c *)(fx32 *)&dir, VEC_Mag(&vel));
            if (o->f814 != 1) {
                Fx_01ffb00c a(o->f6f0);
                Fx_01ffb00c b(0xfc3);
                fx32 k = (o->fb60 ? b : a).v;
                fx32 r = FX_Div(o->f85c << 12, 0x1e000);
                if (r > K_01ffb00c(0x1a4)) {
                    r = 0x1000;
                }
                k += FX_Mul(0x1000 - r, 0x1000 - k);
                vel = Add_01ffb00c(Scale_01ffb00c(vel, k), Scale_01ffb00c(t, 0x1000 - k));
            } else {
                vel = t;
            }
            if (VEC_Mag(&vel) < 0x3000 || (sRacerShared.f18 != 0 && IsAir_01ffb00c(o))) {
                EndDrift_01ffb00c(o);
                o->f8b0 = Normalized_01ffb00c(vel);
                o->f8bc = 0x1000;
            }
            if ((o->f85a && !o->f845) || o->f860 == 0) {
                EndDrift_01ffb00c(o);
                o->f8b0 = Normalized_01ffb00c(vel);
                o->f90c = 0x1e;
                if (o->fc6e && o->f85c > o->f720) {
                    fx32 m = o->fc70 && o->f85c > o->f728 ? 0x1000 : o->fc6f && o->f85c > o->f724 ? 0x800 : 0x266;
                    o->f8bc = 0;
                    vel = t;
                    Boost_01ffb00c(o, m);
                } else {
                    o->f8bc = 0x1000;
                    o->f86c = 0;
                }
            }
            o->f85c++;
        } else {
            fx32 k = o->f8bc;
            if (k != 0) {
                vel = Add_01ffb00c(Scale_01ffb00c(Scale_01ffb00c(o->f8b0, VEC_Mag(&vel)), k), Scale_01ffb00c(vel, 0x1000 - k));
                o->f8bc -= 0x19a;
                if (o->f8bc < K_01ffb00c(0x9c)) {
                    o->f8bc = 0;
                }
            }
            o->f8cc = 0;
            o->f8d0 = 0;
            o->f85c = 0;
        }

        fx32 df = VEC_DotProduct(&vel, &fwd);
        fx32 dr = VEC_DotProduct(&vel, &rt);
        if (o->f85a || o->f908 != 0) {
            o->fa78 = 0;
        } else {
            o->fa78 = df < K_01ffb00c(0x98) ? 1 : 0;
        }
        fx32 grip = o->f7fc != 0 ? 0x99a : !o->f85a && o->f814 != 1 ? FX_Mul(o->f704, o->f86c) : o->f708;
        o->f86c += 0x29;
        if (o->fb60 && o->f86c > K_01ffb00c(0x94)) {
            o->f86c = 0x19a;
        } else if (o->f86c > K_01ffb00c(0x90)) {
            o->f86c = 0x1000;
        }
        SubEq_01ffb00c(vel, Scale2_01ffb00c(rt, dr, grip));

        fx32 top;
        fx32 pw;
        if (o->f814 == 2) {
            pw = o->f6bc;
            top = FX_Mul(o->f6b8, o->f854) + 0x12000;
        } else if (o->f814 == 1) {
            pw = o->f6b4;
            top = FX_Mul(o->f6b0, o->f854) + 0x11000;
        } else {
            pw = o->f6ac;
            top = o->f6a8;
            if (o->f838 == 3 && o->fa5c != 0) {
                top += 0x1800;
            }
        }
        if (o->f834 == 1) {
            top = FX_Mul(top, o->f6a0->f6c);
        }
        if (o->f95c > 0) {
            top = FX_Mul(top, 0xc00);
        }
        o->f764->isDancing = o->f95c > 0 ? 1 : 0;
        o->f7a0->v38(o->f95c > 0);
        if (o->f960 > 0) {
            top = FX_Mul(top, 0xc00);
        }
        if (o->f958 > 0) {
            top = FX_Mul(top, TopScale_01ffb00c(o->f938));
        }
        fx32 q = (Fx_01ffb00c(FX_Div(o->f8c4, o->f6a8)) * FX_01ffb00c(o->f748)).v;
        s32 gear = q >> 12;
        fx32 frac;
        if (gear < 0) {
            gear = 0;
            frac = 0;
        } else if (gear >= o->f748) {
            gear = o->f748 - 1;
            frac = 0x1000;
        } else {
            frac = q & K_01ffb00c(0x8c);
        }
        if (o->f9b0 != gear) {
            if (o->f9b0 < gear) {
                o->f81c = 1;
            } else {
                o->f81c = 0;
            }
        }
        o->f9b0 = gear;
        if (gRace->f77c != 1) {
            if (gear != 0) {
                Gear_01ffb00c tab = kGearBaseRevs;
                if (gear >= 6) {
                    gear = 5;
                }
                fx32 base = tab.v[gear];
                frac = FX_Mul(frac, 0x1000 - base); frac += base;
            }
            if (o->fa78) {
                o->f9b4 = FX_Div(o->f8c4, o->f6c0);
                if (o->f9b4 < K_01ffb00c(0x84)) {
                    o->f9b4 = 0;
                } else if (o->f9b4 > K_01ffb00c(0x80)) {
                    o->f9b4 = 0x1000;
                }
                o->f9b4 = FX_Mul(o->f9b4, 0x99a);
            } else {
                o->f9b4 = frac;
            }
        }
        if (o->f845 && !o->f844 && !o->f85a && !IsAir_01ffb00c(o)) {
            if (df > K_01ffb00c(0x7c)) {
                pw = FX_Mul(-o->f6cc, df);
            } else {
                pw = FX_Mul(-o->f6c4, o->f6c0 + df);
                o->fa78 = 1;
            }
        } else if (!o->f844 || df >= top) {
            pw = FX_Mul(-o->f6c8, df);
        }
        if (o->f85a) {
            pw = FX_Mul(pw, o->f70c);
        }
        if (!(data_01ffff30 & 1)) {
            *(fx32 *)&sRevLimitStart = 0xe66;
            data_01ffff30 |= 1;
        }
        if (!(data_01ffff2c & 1)) {
            *(fx32 *)&sMinPowerScale = 0x800;
            data_01ffff2c |= 1;
        }
        if (!IsAir_01ffb00c(o) && frac > sRevLimitStart) {
            fx32 s = 0x1000 - FX_Mul(frac - sRevLimitStart, FX_Inv(0x1000 - sRevLimitStart));
            if (s < sMinPowerScale) {
                s = sMinPowerScale;
            }
            pw = FX_Mul(pw, s);
        }
        AddScaled_01ffb00c(vel, fwd, pw);
        if (top < VEC_Mag(&vel)) {
            VEC_Normalize(&vel, &vel);
            MulEq_01ffb00c(vel, top);
        }
        o->scl.x = 0x1000;
        o->scl.y = 0x1000;
        o->scl.z = 0x1000;
        o->fa60 = vel;
        fx32 yaw = o->f8c8 + o->f8cc;
        if (!o->fa78) {
            Rot_01ffb00c(mtx, &up, yaw + steer.v);
            o->fb4c = yaw;
        } else {
            yaw = -yaw;
            Rot_01ffb00c(mtx, &up, yaw + steer.v);
            o->fb4c = yaw;
        }
    } else {
        if (o->fad0 == 1) {
            if (o->f124 <= 10) {
                o->fad0 = 2;
                Vec_01ffb00c d(o->fad4.x - o->pos.x, o->fad4.y - o->pos.y, o->fad4.z - o->pos.z); d.y = 0;
                o->fae0 = VEC_Mag(&d);
            } else { o->fad0 = 0; }
        }
        if (o->f124 == 6) {
            RacerAnimator_PlayJumpTakeOff(o->f764);
            o->f661 = 1;
        }
        if (!o->f1cc || o->f1dc > 0x64000) {
            o->f660 = 1;
        }
        if (o->fad0 == 2) {
            o->f664 = 0;
            fx32 dx = ABS_01ffb00c(o->pos.x - o->fad4.x);
            fx32 dy = ABS_01ffb00c(o->pos.y - o->fad4.y);
            fx32 dz = ABS_01ffb00c(o->pos.z - o->fad4.z);
            if (MAX_01ffb00c(dx, MAX_01ffb00c(dy, dz)) < 0x32000) {
                o->fad0 = 0;
            } else if (o->f13c != 0) {
                o->fad0 = 0;
                o->f984 = 1;
            } else {
                if (!(data_01ffff28 & 1)) {
                    data_01ffff28 |= 1;
                }
                Vec_01ffb00c e(o->fad4.x - o->pos.x, o->fad4.y - o->pos.y, o->fad4.z - o->pos.z); e.y = 0;
                fx32 h = VEC_Mag(&e);
                fx32 tx = o->fad4.x;
                fx32 ty = o->fad4.y;
                fx32 tz = o->fad4.z;
                if (!(data_01ffff24 & 1)) {
                    data_01ffff24 |= 1;
                }
                h = FX_Mul(h, K_01ffb00c(0x78));
                if (h < K_01ffb00c(0x74)) {
                    h = 0;
                }
                ty += h;
                Vec_01ffb00c d(tx - o->pos.x, ty - o->pos.y, tz - o->pos.z);
                VEC_Normalize(&d, &d);
                fx32 len = VEC_Mag(&o->fa60);
                if (len < 0xc000) {
                    len = 0xc000;
                }
                o->fa60 = ScaleC_01ffb00c(d, len);
                o->fb4c = FxMul_01ffb00c(VEC_DotProduct(&o->right2, &d), 0x52);
                AddEq_01ffb00c(o->fad4, Scale2_01ffb00c(o->right, o->f8c8, o->f714));
            }
        }
        s32 n = o->fad0 == 2 ? 6 : 10;
        Rot_01ffb00c(mtx, &o->up2, o->fb4c + steer.v);
        o->fb4c = FX_Mul(o->fb4c, 0xf9a);
        Mtx33_01ffb00c m;
        Rot_01ffb00c(&m, &o->right2, n);
        Mtx33_Mul(mtx, &m, mtx);
        AddEq_01ffb00c(o->fa60, Scale2_01ffb00c(o->right, o->f8c8, o->f710));
    }

    if (o->f834 == 0 && !o->f85a && o->fb7e == 1) {
        STAudio_Stop(0x3ee668be);
        o->fb7e = 0;
    }
    fx32 prev = o->f8c4;
    if (gRace->f77c == 1) {
        o->fa60.x = 0;
        o->fa60.z = 0;
    }
    o->f8c4 = VEC_Mag(&o->fa60);
    if (K_01ffb00c(0x64) == prev && K_01ffb00c(0x6c) != o->f8c4 && (o->f844 || o->f845)) {
        RacerAnimator_PlayGo(o->f764);
    }
    fx32 g = o->f858 ? 0x133 : o->f859 ? -0x133 : 0;
    Vec_01ffb00c grav(0, 0x1000, 0);
    if (o->fb61 && (o->f120 == 1 || o->f124 < 0x1e)) {
        MTX_MultVec33(&grav, (const Mtx33_01ffb00c *)&o->right2, &grav);
        o->fb62 = 0;
    } else {
        o->fb62 = 1;
    }
    MulEq_01ffb00c(grav, o->f718 + g);
    AddEq_01ffb00c(o->fa60, grav);
    if (o->f120 && o->f8c4 < K_01ffb00c(0x130) && (!o->f844 || o->fa78) && (!o->f845 || o->fa78 != 1)) {
        o->f8c4 = 0;
        o->fa60.x = 0;
        o->fa60.y = 0;
        o->fa60.z = 0;
    }
    *out = o->fa60;
}
