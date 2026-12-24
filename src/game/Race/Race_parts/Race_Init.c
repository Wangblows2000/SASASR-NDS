// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"
#ifdef PLATFORM_DC
#include "local_session.h"
extern "C" void dc_prepare_models(void);    /* platform/prepare.c */
#endif

typedef struct AnimPlayer AnimPlayer;
typedef struct AnimSlot AnimSlot;
typedef struct AnimTrack AnimTrack;
typedef struct CamSt_02030384 CamSt_02030384;
typedef struct Cam_02030384 Cam_02030384;
typedef struct CellInfo CellInfo;
typedef struct CharInfo CharInfo;
typedef struct Config_02030384 Config_02030384;
typedef struct Drawable Drawable;
typedef struct Entity Entity;
typedef struct Entity_vtbl Entity_vtbl;
typedef struct FogArea FogArea;
typedef struct GhostNode GhostNode;
typedef struct GhostTrack GhostTrack;
typedef struct GridCell GridCell;
typedef struct Grid_02030384 Grid_02030384;
typedef struct HudPositionCounter HudPositionCounter;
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
typedef struct Mtx33_02030384 Mtx33_02030384;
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
typedef struct Names_02030384 Names_02030384;
typedef struct PaletteInfo PaletteInfo;
typedef struct PathNode PathNode;
typedef struct Prop Prop;
typedef struct Racer Racer;
typedef struct RacerAnimator RacerAnimator;
typedef struct RacerController RacerController;
typedef struct RacerCounters RacerCounters;
typedef struct RacerSoundSource RacerSoundSource;
typedef struct Random Random;
typedef struct RayHit RayHit;
typedef struct SafePoint SafePoint;
typedef struct SceneLight SceneLight;
typedef struct Sprite Sprite;
typedef struct TexAnim TexAnim;
typedef struct TexAnimEntry TexAnimEntry;
typedef struct TexAnimFile TexAnimFile;
typedef struct TexAnimState TexAnimState;
typedef struct TextureSlot TextureSlot;
typedef struct Track Track;
typedef struct TrackInfo TrackInfo;
typedef struct TrackInfoMapEntry TrackInfoMapEntry;
typedef struct TrackNameMapEntry TrackNameMapEntry;
typedef struct TrackPath TrackPath;
typedef struct TrackRay TrackRay;
typedef struct TrackTable TrackTable;
typedef struct TrackTriangle TrackTriangle;
typedef struct Trail Trail;
typedef struct Trap Trap;
typedef struct TripleShotHits TripleShotHits;
typedef struct UnkStruct_Handle4 UnkStruct_Handle4;
typedef struct VecFx32 VecFx32;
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

struct FogArea {
    /* 000 */ u16 clearColour;
    /* 002 */ u8 fogEnabled;
    /* 003 */ u8 pad_3[0x1];
    /* 004 */ u16 fogColour;
    /* 006 */ u8 pad_6[0x2];
    /* 008 */ s32 fogOffset;
    /* 00c */ s32 fogSlope;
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

struct GridCell {
    /* 000 */ u16 any;  /* 0 = cell is empty */
    /* 002 */ u16 count[3];  /* one list per surface class */
    /* 008 */ const u16 *list[3];  /* triangle indices */
};

struct MinimapItem {
    /* 000 */ u8 isActive;
    /* 001 */ u8 pad_1[0x3];
    /* 004 */ s32 type;  /* MinimapItemType */
    /* 008 */ const char *spriteName;  /* loaded from "Sprites/MapIcons/%s" */
    /* 00c */ void *owner;  /* object that gives the position */
    /* 010 */ Sprite *sprite;
};

struct HudPositionCounter {
    /* 000 */ const void *vtable;
    /* 004 */ u16 mask;  /* 1 << HudElementType */
    /* 006 */ u8 screen;  /* HudScreen */
    /* 007 */ u8 isShown;  /* sprites are in VRAM; Draw does nothing when 0 */
    /* 008 */ u32 position;  /* Racer+b58, at most racerCount and 6 */
    /* 00c */ u32 racerCount;
    /* 010 */ u32 lastRacerCount;  /* last count of not eliminated racers, kept after the local racer has finished */
    /* 014 */ fx32 totalX;  /* written by the constructor, never read here */
    /* 018 */ fx32 y;
    /* 01c */ fx32 positionX;
    /* 020 */ fx32 slashX;
    /* 024 */ Sprite *label;  /* txt_TOP_RACE_hud cell 1 "POS" */
    /* 028 */ Sprite *positionDigit;  /* 28..30 is also walked as an array of 3 */
    /* 02c */ Sprite *slash;
    /* 030 */ Sprite *totalDigit;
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

struct PathNode {
    /* 000 */ VecFx32 pos;
    /* 00c */ s16 up[3];  /* unit vector */
    /* 012 */ s16 side[3];  /* unit vector across the road */
    /* 018 */ s16 width;
    /* 01a */ u16 segment : 5;
    /* 01a */ u16 flags : 4;  /* PathNodeFlags */
    /* 01a */ u16 fogArea : 4;  /* seg10, f = none */
    /* 01a */ u16 zone : 3;  /* PathZone, seg10 */
    /* 01c */ fx32 distance;  /* along the segment */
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

struct SceneLight {
    /* 000 */ VecFx32 direction;  /* start (-7fff, 0, 0) */
    /* 00c */ u16 colour;  /* start 7c1f */
    /* 00e */ u16 ambient;  /* race default 3e34 */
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

struct Track {
    /* 000 */ Entity base;
    /* 050 */ s32 musicId;  /* sequence number in ssr.sdat, from kMusicIds */
    /* 054 */ Model *sections[32];  /* "Track%d" */
    /* 0d4 */ Model *overlays[32];  /* "l%d" */
    /* 154 */ s32 sectionCount;
    /* 158 */ s32 visibleSection;
    /* 15c */ u32 *visibilityMasks;  /* one per section */
    /* 160 */ s32 fogAreaCount;
    /* 164 */ s32 fogAreaCapacity;  /* 16 */
    /* 168 */ FogArea *fogAreas;
    /* 16c */ FogArea currentFog;
    /* 17c */ FogArea previousFog;
    /* 18c */ s32 fogAreaIndex;  /* f = none */
    /* 190 */ fx32 fogBlend;  /* 1.0 down to 0 */
    /* 194 */ Model *distantObjects;
    /* 198 */ VecFx32 unk_198[6];  /* points beside the start line (40.0 left and right, 20.0 up) */
    /* 1e0 */ VecFx32 unk_1e0[6];  /* their directions; no reader found */
    /* 228 */ u8 unk_228[6];
    /* 22e */ u8 pad_22e[0x2];
    /* 230 */ s32 *bounds;  /* x0, x1, z0, z1 */
    /* 234 */ VecFx32 *vertices;
    /* 238 */ TrackTriangle *triangles;
    /* 23c */ fx32 cellSizeX;
    /* 240 */ fx32 cellSizeZ;
    /* 244 */ s64 cellScaleX;  /* 1 / cell size, 32.32 */
    /* 24c */ s64 cellScaleZ;
    /* 254 */ GridCell *cells[48][48];  /* [x][z], pointers into "TrackCol" */
    /* 2654 */ TrackTriangle *lastHit;  /* used by the ray casts in seg00 */
    /* 2658 */ TrackPath *path;
    /* 265c */ Prop *props[48];  /* "Prop%d", section number per prop in "Sections" */
    /* 271c */ s32 propCount;
    /* 2720 */ fx32 length;
};

struct TrackInfo {
    /* 000 */ char name [0x14];  /* folder below Tracks */
    /* 014 */ s32 theme;
    /* 018 */ s32 difficulty;  /* 0 easy, 1 medium, 2 hard */
    /* 01c */ s32 trackIndex;  /* 0..23, -1 = none */
    /* 020 */ u8 isArena;
};

struct TrackInfoMapEntry {
    /* 000 */ u32 key;
    /* 004 */ TrackInfo info;
};

struct TrackNameMapEntry {
    /* 000 */ u32 nameHash;
    /* 004 */ s32 theme;
    /* 008 */ s32 difficulty;
};

struct TrackPath {
    /* 000 */ PathNode *nodes;
    /* 004 */ s32 nodeCount;
    /* 008 */ struct { s32 start, count; } *segments;
    /* 00c */ s32 segmentCount;
    /* 010 */ struct { s32 from, to; } *links;
    /* 014 */ s32 linkCount;
};

struct TrackTable {
    /* 000 */ s32 current;  /* index into infos */
    /* 004 */ struct { s32 count, capacity; TrackInfoMapEntry *entries; } infos;  /* sorted by key */
    /* 010 */ struct { s32 count, capacity; TrackNameMapEntry *entries; } names;  /* sorted by hash */
    /* 01c */ char **folderNames;
    /* 020 */ s32 folderCount;
};

struct TrackTriangle {
    /* 000 */ u16 v0;  /* indices into Track.vertices: corner and the two edge vectors */
    /* 002 */ u16 e1;
    /* 004 */ u16 e2;
    /* 006 */ s16 normal[3];  /* 1.3.12 */
    /* 00c */ u16 attr;  /* low byte = track section, high byte = surface class */
    /* 00e */ u16 colour;  /* RGB555 baked ground light, tints the racer */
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

struct UnkStruct_Handle4 {
    u32 v;
};

struct Mtx33_02030384 {
    fx32 m[9];
};

struct CamSt_02030384 {
    u8 pad0[9];
    u8 f9;
    u8 padA[0x10 - 0xa];
    s32 f10;
    u8 pad14[4];
    s32 f18;
    s32 f1c;
};

struct Cam_02030384 {
    u8 pad0[4];
    CamSt_02030384 *f4;
};

struct Names_02030384 {
    u8 pad0[0x60];
    u16 racer[20];
    u16 track[1];
};

struct Grid_02030384 {
    u8 pad0[0x58];
    s32 f58[8];
    s32 f78[8];
    s32 f98[8];
};

struct Config_02030384 {
    u8 pad0[0x174];
    Names_02030384 names;
    u8 pad1[0xacc - 0x174 - sizeof(Names_02030384)];
    u8 padacc[0xb08 - 0xacc];
    u32 fb08;
    s32 fb0c;
    u8 padb10[0xb18 - 0xb10];
    s32 fb18;
    s32 fb1c;
    u8 padb20[4];
    s32 fb24[8];
    s32 fb44[8];
    s32 fb64[8];
    s32 fb84;
    s32 fb88;
    s32 fb8c;
    s32 fb90;
    u8 padb94[0xbcd - 0xb94];
    u8 fbcd;
    u8 padbce;
    u8 fbcf;
    u8 padbd0[2];
    u8 fbd2;
    u8 padbd3[5];
    s32 fbd8;
};

extern "C" {

}

struct Vec_02030384 {
    fx32 x, y, z;
    Vec_02030384() {}
    Vec_02030384(fx32 a, fx32 b, fx32 c) { x = a; y = b; z = c; }
    void operator=(const Vec_02030384 &v) { x = v.x; y = v.y; z = v.z; }
};

/* Per-mode race rules object (vtable owner of f60). */
struct Rules_02030384 {
    virtual void v0();
    virtual void v1();
    virtual void Init();
    virtual void PostLoad();
    virtual void Start();
};

/* Allocation views used while constructing the rules object. */

struct Snd_02030384 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(u16 a);
    virtual void v19();
    virtual void v1a(u32 a);
    virtual void v1b();
    virtual void v1c(s32 a);
};

struct Model_02030384 {
    u8 pad0[0x20];
    Vec_02030384 *pos;
    Mtx33_02030384 *rot;
    Vec_02030384 *scale;
    u8 pad2c[0x2f - 0x2c];
    u8 f2f;
    u8 pad30[0x5c - 0x30];
    BOOL (*f5c)(void);
    s32 f60;
    s32 (*f64)(void);
    s32 f68;
    void SetVisible(BOOL (*f)(void), s32 a) { f5c = f; f60 = a; }
    void SetColor(s32 (*f)(void), s32 a) { f64 = f; f68 = a; }
    void SetTransform(Vec_02030384 *p, Mtx33_02030384 *r, Vec_02030384 *s) { pos = p; rot = r; scale = s; }
};

struct RacerParams_02030384 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    u8 f10;
    RacerParams_02030384() { f0 = 0; f4 = 0; f8 = 0; fc = 0; f10 = 0; }
};

struct LoadParams_02030384 {
    UnkStruct_Handle4 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    u8 f14;
    s32 f18;
    LoadParams_02030384() { *(s32 *)&f0 = -1; f8 = 0; fc = 0; f10 = 1; f14 = 0; f18 = 0; }
};

struct Scene_02030384_Race_Init {
    u8 pad0[4];
    Model_02030384 *f4;
    u8 pad8[4];
    Vec_02030384 fc;
    Mtx33_02030384 f18;
    Vec_02030384 f3c;
    Cam_02030384 *f48;
    void *f4c;
    void *f50;
    void *f54;
    void *f58;
    void *f5c;
    Rules_02030384 *f60;
    u8 pad64[0x774 - 0x64];
    s32 f774;
    s32 f778;
    s32 f77c;
    s32 f780;
    u8 f784;
    u8 f785;
    u8 pad786[2];
    s32 f788;
    u8 f78c;
    u8 f78d;
    u8 pad78e[0x794 - 0x78e];
    u8 f794;
    u8 pad795[0x79c - 0x795];
    u32 f79c;
    s32 f7a0;
    u8 pad7a4[4];
    s32 f7a8;
    u8 pad7ac[0x7c4 - 0x7ac];
    s32 f7c4;
    u8 f7c8;
    u8 pad7c9[3];
    s32 f7cc;
};

extern "C" {
extern Track *gTrack;
extern Config_02030384 *gGameData;
extern void *data_027e0060;
extern Racer *gRacers[];
extern TrackTable *gTrackTable;
extern void *data_027e018c;
extern void *gRenderList;
extern Scene_02030384_Race_Init *gRace;
extern u8 RaceMode_vtable[];
extern u8 TimeTrialMode_vtable[];
extern u8 NetRaceMode_vtable[];
extern char data_02106d5c[];
extern char data_02106d64[];
extern char data_02106d6c[];
extern char data_02106d74[];
extern void *gResourceManager;
extern void *gAssetCache;
extern const Mtx33_02030384 kMtx33Identity;
extern SceneLight *gSceneLight;
extern void *sWeatherParticles;
extern void *gAudioManager;

void EntityShadow_LoadResources(void);
void *_Znwm(u32 size);
void *MissionRaceMode_ctor(void *);
void *MissionEliminatorMode_ctor(void *);
void *MissionTimedGatesMode_ctor(void *);
void *MissionGatesMode_ctor(void *);
void *MissionDriftMode_ctor(void *);
void *MissionCollectMode_ctor(void *);
void *MissionAvoidMode_ctor(void *);
void *MissionAirTargetMode_ctor(void *);
void *MissionBattleMode_ctor(void *);
void *MissionHitContestMode_ctor(void *);
void *NetMode_ctor(void *);
void *NetEliminatorMode_ctor(void *);
void *NetBattleMode_ctor(void *);
void *MissionTutorialMode_ctor(void *);
Track *TrackTable_LoadTrackByName(TrackTable *t, s32 id);
void SaveData_IncrementU16(void *names, u16 *id);
Track *TrackTable_LoadTrack(TrackTable *t, u32 a, u32 b);
void *PauseMenu_ctor(void *);
s32 NetManager_GetLinkType(void *);
void *NetErrorMenu_ctor(void *);
void *Hud_ctor(void *);
void *ResultsPanel_ctor(void *);
void *MissionEndMessages_ctor(void *);
u32 NameHash_FromString(UnkStruct_Handle4 *h, const char *s);
Racer *EntityManager_CreateEntity(void *g, UnkStruct_Handle4 h, UnkStruct_Handle4 n, RacerParams_02030384 *p);
void RaceResults_SetupRacers(void *, s32 n);
extern void *gRaceResults;
void Hud_SetRacer(void *, Racer *);
void Racer_SetMinimapType(Racer *, s32);
s32 NetManager_GetClientLink(void *);
s32 NetManager_GetHostLink(void *);
void *NetManager_GetSession(void *);
void NetSession_SetState(void *, s32);
void Hud_StartCountdown(void *);
void Racer_SetEngineSoundOn(Racer *, s32);
void Hud_AddElement(void *, u32, s32);
Cam_02030384 *CameraManager_ctor(void *);
void CameraManager_SetTarget(Cam_02030384 *, Racer *);
BOOL ResourceManager_HasResource(void *, UnkStruct_Handle4, UnkStruct_Handle4);
void *ModelData_Load(UnkStruct_Handle4 a, const char *b, u32 c, UnkStruct_Handle4 d, u8 e, u8 f);
Model_02030384 *Model_Create(void *res, ...);
void RenderList_Add(void *, void *, s32);
void AssetCache_Release(void *, void *);
BOOL Race_BeginSkydomeDraw(void);
s32 Race_EndSkydomeDraw(void);
void EntityManager_LoadEntities(void *g, UnkStruct_Handle4 a, UnkStruct_Handle4 b, void *cb, s32 group);
void Racer_PlaceAtStartPoint(Racer *);
void SceneLight_Set(SceneLight *, const Vec_02030384 *, u16);
void Racer_InitSounds(Racer *);
void Track_FinishPath(Track *);
void CameraManager_SetCamera(Cam_02030384 *, s32, s32);
void CameraManager_ResetCurrent(Cam_02030384 *);
void Hud_HideScreen(void *, s32);
void Hud_ShowContinuePrompt(void *);
void Hud_Enter(void *);
void Hud_EnableElements(void *);
void *WeatherParticles_ctor(void *);
void Race_OnNetStateChanged(void *, void *);
void Race_OnNetMessage(void *, void *);
void NetSession_SetStateCallback(void *, s32, void (*)(void *, void *));
void NetSession_SetMessageCallback(void *, s32, void (*)(void *, void *));
s32 NetManager_GetWfsShare(void *);
void AudioManager_PlayMusic(void *, u32);
Snd_02030384 *STAudio_GetManager(void);
void Track_PlayIntroMusic(Track *);
}

#pragma thumb on

static inline UnkStruct_Handle4 Hash(const char *s)
{
    UnkStruct_Handle4 h;
    h.v = NameHash_FromString(&h, s);
    return h;
}

static inline UnkStruct_Handle4 None(void)
{
    UnkStruct_Handle4 h;
    h.v = -1;
    return h;
}

static inline void *New(u32 size, void *(*ctor)(void *))
{
    void *p = _Znwm(size);
    if (p != NULL) {
        p = ctor(p);
    }
    return p;
}

static inline void *NewRaw(u32 size, const void *vt)
{
    HudPositionCounter *p = (HudPositionCounter *)_Znwm(size);
    if (p != NULL) {
        p->vtable = vt;
    }
    return p;
}

static inline void *NewBase239a0(const void *vt)
{
    HudPositionCounter *p = (HudPositionCounter *)_Znwm(0x14);
    if (p != NULL) {
        NetMode_ctor(p);
        p->vtable = vt;
    }
    return p;
}

static inline BOOL IsMode2(void)
{
    return (BOOL)(*(u16 *)DSSHARED(0x02fffc40) == 2 ? TRUE : FALSE);
}

static inline void UseTrackName(Names_02030384 *n, s32 i)
{
    SaveData_IncrementU16(n, &n->track[i]);
}

static inline void UseRacerName(Names_02030384 *n, s32 i)
{
    SaveData_IncrementU16(n, &n->racer[i]);
}

/* Reads the config pointer through an integer address. The plain global gives
 * the same instructions here, but CW then keeps &data_027e018c instead of
 * &gTrack in r6 from the function entry. */
static inline Config_02030384 *Config(void)
{
    return *(Config_02030384 **)((u32)&gGameData);
}

static inline TrackInfoMapEntry *CurEvent(void)
{
    return &gTrackTable->infos.entries[gTrackTable->current];
}

static inline void SetVec(s32 *v, fx32 s)
{
    v[0] = s;
    v[1] = s;
    v[2] = s;
}

extern "C" void Race_Init(Scene_02030384_Race_Init *o)
{
    s32 i;
    BOOL ok;
    Racer *found;

    EntityShadow_LoadResources();
    o->f7a8 = 0;
    o->f7c4 = 0;
    o->f7c8 = 0;
    o->f7cc = 0;
    gGameData->fbcd = 1;
    switch (gGameData->fb08) {
    case 0:
    default:
        gGameData->fbcd = 0;
        o->f60 = (Rules_02030384 *)NewRaw(0x10, RaceMode_vtable);
        break;
    case 1:
        gGameData->fbcd = 0;
        gGameData->fb18 = 0;
        gGameData->fb1c = 0;
        o->f60 = (Rules_02030384 *)NewRaw(0xc, TimeTrialMode_vtable);
        break;
    case 2:
        gGameData->fbcd = 0;
        o->f60 = (Rules_02030384 *)New(0x214, MissionRaceMode_ctor);
        break;
    case 3:
        gGameData->fbcd = 0;
        o->f60 = (Rules_02030384 *)New(0x218, MissionEliminatorMode_ctor);
        break;
    case 4:
        o->f60 = (Rules_02030384 *)New(0x214, MissionTimedGatesMode_ctor);
        break;
    case 5:
        o->f60 = (Rules_02030384 *)New(0x230, MissionGatesMode_ctor);
        break;
    case 6:
        o->f60 = (Rules_02030384 *)New(0x214, MissionDriftMode_ctor);
        break;
    case 7:
        gGameData->fbcd = 0;
        o->f60 = (Rules_02030384 *)New(0x21c, MissionCollectMode_ctor);
        break;
    case 8:
        o->f60 = (Rules_02030384 *)New(0x214, MissionAvoidMode_ctor);
        break;
    case 9:
        o->f60 = (Rules_02030384 *)New(0x25c, MissionAirTargetMode_ctor);
        break;
    case 10:
        o->f60 = (Rules_02030384 *)New(0x234, MissionBattleMode_ctor);
        break;
    case 11:
        o->f60 = (Rules_02030384 *)New(0x220, MissionHitContestMode_ctor);
        break;
    case 15:
        o->f60 = (Rules_02030384 *)NewBase239a0(NetRaceMode_vtable);
        break;
    case 12:
        o->f60 = (Rules_02030384 *)NewBase239a0(NetRaceMode_vtable);
        break;
    case 13:
        o->f60 = (Rules_02030384 *)New(0x14, NetEliminatorMode_ctor);
        break;
    case 14:
        o->f60 = (Rules_02030384 *)New(0x34, NetBattleMode_ctor);
        break;
    case 16:
        o->f60 = (Rules_02030384 *)New(0x22c, MissionTutorialMode_ctor);
        break;
    }
    o->f60->Init();
    if (gGameData->fb84 != 0) {
        gTrack = TrackTable_LoadTrackByName(gTrackTable, gGameData->fb84);
        UseTrackName(&gGameData->names, gGameData->fbd8);
    } else {
        gTrack = TrackTable_LoadTrack(gTrackTable, gGameData->fb88, gGameData->fb8c);
    }
    {
    RacerParams_02030384 rp;
    o->f50 = New(0x3c, PauseMenu_ctor);
    o->f78c = 0;
    o->f78d = 1;
#ifdef PLATFORM_DC
    o->f794 = TRUE;     /* the race may stop: nobody is on another console */
#else
    o->f794 = NetManager_GetLinkType(data_027e018c) ? FALSE : TRUE;
#endif
    o->f54 = NetManager_GetLinkType(data_027e018c) == 0 ? NULL : New(0x44, NetErrorMenu_ctor);
    o->f4c = New(0x120, Hud_ctor);
    o->f58 = New(0xb4, ResultsPanel_ctor);
    o->f5c = New(8, MissionEndMessages_ctor);
    o->f774 = gGameData->fb0c;
    o->f778 = gGameData->fb08;
    for (i = 0; i < o->f774; i++) {
        rp.f0 = Config()->fb24[i];
        if (rp.f0 == 2) {
            Config()->fbcf = 0;
        }
        {
            Grid_02030384 *gr = (Grid_02030384 *)&gGameData->padacc;
            rp.f4 = gr->f78[i];
            rp.f8 = i;
            rp.fc = gr->f98[i];
        }
        if (gGameData->fb08 == 1) {
            rp.f10 = 1;
        }
        gRacers[i] = EntityManager_CreateEntity(data_027e0060, Hash(data_02106d5c), None(), &rp);
    }
    }
    RaceResults_SetupRacers(gRaceResults, o->f774);
    found = 0;
    ok = FALSE;
    for (i = 0; i < o->f774; i++) {
        if (gGameData->fb24[i] == 0) {
            /* volatile: the id is loaded before the names pointer is built */
            s32 id = *(volatile s32 *)&gRacers[i]->character;
            UseRacerName(&gGameData->names, id);
            found = gRacers[i];
            Hud_SetRacer(o->f4c, found);
            ok = TRUE;
            break;
        }
    }
    if (!ok) {
        i = 0;
        Hud_SetRacer(o->f4c, gRacers[0]);
        Racer_SetMinimapType(gRacers[0], 1);
    }
    o->f77c = 1;
#ifdef PLATFORM_DC
    if (NetManager_GetLinkType(data_027e018c)) {
        gGameData->fbcf = 0;    /* no flight over the track, as with network racers */
    }
#endif
    o->f784 = gGameData->fbcf;
    if (o->f784 == 0) {
        if (NetManager_GetLinkType(data_027e018c)) {
            o->f77c = 0;
            if (NetManager_GetClientLink(data_027e018c) || NetManager_GetHostLink(data_027e018c)) {
                NetSession_SetState(NetManager_GetSession(data_027e018c), 0xc9);
                o->f7a0 = 0;
            } else {
                NetSession_SetState(NetManager_GetSession(data_027e018c), 0xca);
            }
        } else {
            s32 j;
            Hud_StartCountdown(o->f4c);
            o->f77c = 1;
            for (j = 0; j < gRace->f774; j++) {
                Racer_SetEngineSoundOn(gRacers[j], 1);
            }
        }
    }
    o->f780 = 0xb4;
    o->f785 = 0;
    Hud_AddElement(o->f4c, 10, 0);
    Hud_AddElement(o->f4c, 12, 0);
    o->f60->PostLoad();
    Hud_AddElement(o->f4c, 8, 0);
    o->f48 = (Cam_02030384 *)New(0x8c, (void *(*)(void *))CameraManager_ctor);
    CameraManager_SetTarget(o->f48, gRacers[i]);
    {
        LoadParams_02030384 lp;
        BOOL sky = FALSE;
        if (ResourceManager_HasResource(gResourceManager, Hash(data_02106d6c), Hash(data_02106d64)) && !gGameData->fbd2) {
            sky = TRUE;
        }
        if (sky) {
            void *res = ModelData_Load(Hash(data_02106d6c), data_02106d64, 0, None(), 0, 0);
            o->f4 = Model_Create(res);
            RenderList_Add(gRenderList, o->f4, 0);
            if (res != NULL) {
                AssetCache_Release(gAssetCache, res);
            }
            o->f4->SetVisible(Race_BeginSkydomeDraw, 0);
            o->f4->SetColor(Race_EndSkydomeDraw, 0);
            o->f4->f2f = 0;
            o->f18 = kMtx33Identity;
            o->fc.x = 0;
            o->fc.y = 0;
            o->fc.z = 0;
            if (CurEvent()->info.theme == 4) {
                Vec_02030384 v;
                SetVec((s32 *)&v, 0x24e000);
                o->f3c = v;
            } else {
                Vec_02030384 v;
                SetVec((s32 *)&v, 0x258000);
                o->f3c = v;
            }
            o->f4->SetTransform(&o->fc, &o->f18, &o->f3c);
        } else {
            o->f4 = 0;
        }
    }
    {
        Config_02030384 *cfg = gGameData;
        if (!cfg->fbd2) {
            EntityManager_LoadEntities(data_027e0060, Hash(data_02106d6c), Hash(data_02106d74), 0, cfg->fb90);
        }
    }
    if (CurEvent()->info.isArena) {
        s32 j;
        for (j = 0; j < o->f774; j++) {
            Racer_PlaceAtStartPoint(gRacers[j]);
        }
    }
    {
        Vec_02030384 dir;
        gSceneLight->ambient = 0x3e34;
        dir.x = 0x1000;
        dir.y = -0x1000;
        dir.z = 0;
        SceneLight_Set(gSceneLight, &dir, 0x7fff);
    }
    if (found != NULL) {
        Racer_InitSounds(found);
    }
    Track_FinishPath(gTrack);
    if (o->f77c == 1) {
        if (o->f784) {
        CamSt_02030384 *st;
        CameraManager_SetCamera(o->f48, 1, 0);
        st = o->f48->f4;
        st->f9 = 1;
        st->f10 = 0;
        st->f18 = 0;
        st->f1c = -1;
        CameraManager_ResetCurrent(o->f48);
        Hud_HideScreen(gRace->f4c, 0);
        Hud_ShowContinuePrompt(gRace->f4c);
        } else {
            CameraManager_SetCamera(o->f48, 0, 0);
        }
    } else {
        CameraManager_SetCamera(o->f48, 0, 0);
    }
    o->f788 = 0x1e;
    {
        TrackInfoMapEntry *ev = CurEvent();
        if (((ev->info.theme == 1 && ev->info.difficulty != 2) || ev->info.theme == 7) && !gGameData->fbd2) {
            sWeatherParticles = New(0x1dc, WeatherParticles_ctor);
            RenderList_Add(gRenderList, sWeatherParticles, 2);
        }
    }
    o->f60->Start();
    NetSession_SetStateCallback(NetManager_GetSession(data_027e018c), 0, Race_OnNetStateChanged);
    NetSession_SetMessageCallback(NetManager_GetSession(data_027e018c), 0, Race_OnNetMessage);
    if (IsMode2() || NetManager_GetWfsShare(data_027e018c)) {
        AudioManager_PlayMusic(gAudioManager, gTrack->musicId);
        STAudio_GetManager()->v1c(1);
    } else {
        switch (NetManager_GetLinkType(data_027e018c)) {
        case 0:
            Track_PlayIntroMusic(gTrack);
            break;
        case 1:
        case 2:
            break;
        case 3:
            STAudio_GetManager()->v18(gTrack->musicId);
            STAudio_GetManager()->v1a(0x46);
            break;
        }
    }
    if (NetManager_GetLinkType(data_027e018c) && o->f77c == 0) {
        o->f79c = *(u32 *)DSSHARED(0x02fffc3c);
    }
    if (!IsMode2() && !NetManager_GetWfsShare(data_027e018c)) {
        Hud_Enter(gRace->f4c);
        Hud_EnableElements(gRace->f4c);
    }
#ifdef PLATFORM_DC
    LocalSplit_Init();
    dc_prepare_models();
#endif
}

#pragma thumb reset
