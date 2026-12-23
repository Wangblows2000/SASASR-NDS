#include <nitro/types.h>
#include "base.h"

typedef struct AnimPlayer AnimPlayer;
typedef struct AnimSlot AnimSlot;
typedef struct AnimTrack AnimTrack;
typedef struct Entity Entity;
typedef struct Entity_vtbl Entity_vtbl;
typedef struct Gate Gate;
typedef struct GateList GateList;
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
typedef struct NameHash NameHash;
typedef struct TexAnim TexAnim;
typedef struct TexAnimEntry TexAnimEntry;
typedef struct TexAnimFile TexAnimFile;
typedef struct TexAnimState TexAnimState;
typedef struct TextureSlot TextureSlot;
typedef struct UnkInfo_02020f0c UnkInfo_02020f0c;
typedef struct UnkObj_02020f0c UnkObj_02020f0c;
typedef struct UnkTable_02020f0c UnkTable_02020f0c;
typedef struct VecFx32 VecFx32;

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

struct Gate {
    /* 000 */ Entity base;
    /* 050 */ s32 pathNode;
    /* 054 */ s32 unk_54;
    /* 058 */ u8 clampToGround;
    /* 059 */ u8 pad_59[0x3];
    /* 05c */ s32 size;  /* GateSize */
    /* 060 */ s32 colour;  /* GateColour */
    /* 064 */ s32 timeBonus;  /* seconds: 2, 5, 10, 15, -5, -10 */
};

struct GateList {
    /* 000 */ s32 count;
    /* 004 */ s32 passedCount;
    /* 008 */ Gate *items[100];
    /* 198 */ u8 passed[100];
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

struct UnkInfo_02020f0c {
    u8 pad0[0x1c];
    s32 key;
};

struct UnkTable_02020f0c {
    UnkInfo_02020f0c *base;
    s32 n;
};

struct UnkObj_02020f0c {
    u8 pad0[0x50];
    s32 idx;
};

/* Object list used by GateList_Reset..func_02021xxx. */

#pragma thumb on

extern u8 *gTrack;

void GateList_Add(GateList *p, UnkObj_02020f0c *obj) {
    s32 i;
    s32 key;
    s32 count;
    s32 j;
    count = p->count;
    if (count >= 100) {
        return;
    }
    if ((*(UnkTable_02020f0c **)(gTrack + 0x2658))->n > 1) {
        key = (*(UnkTable_02020f0c **)(gTrack + 0x2658))->base[obj->idx].key;
        for (i = 0; i <= count; i++) {
            if (i == count || key < (*(UnkTable_02020f0c **)(gTrack + 0x2658))->base[((UnkObj_02020f0c *)p->items[i])->idx].key) {
                for (j = count; j > i; j--) {
                    p->items[j] = p->items[j - 1];
                }
                p->items[i] = (Gate *)obj;
                break;
            }
        }
        p->count++;
    } else {
        p->items[p->count++] = (Gate *)obj;
    }
}

#pragma thumb reset
