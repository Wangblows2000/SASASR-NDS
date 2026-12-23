#ifndef GAME_TRACK_TRACK_H
#define GAME_TRACK_TRACK_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "game/Entities/Entity.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Drawable Drawable;
typedef struct Entity Entity;
typedef struct FileSystemState FileSystemState;
typedef struct FogArea FogArea;
typedef struct GridCell GridCell;
typedef struct Hit_01ffe080_Track_Raycast Hit_01ffe080_Track_Raycast;
typedef struct List_02033668 List_02033668;
typedef struct Model Model;
typedef struct NameHash NameHash;
typedef struct Obj_02033668 Obj_02033668;
typedef struct PathNode PathNode;
typedef struct Prop Prop;
typedef struct RayHit RayHit;
typedef struct Ray_01ffe3c0_Track_UpdateRay Ray_01ffe3c0_Track_UpdateRay;
typedef struct Self_02032468_Track_Init Self_02032468_Track_Init;
typedef struct Track Track;
typedef struct TrackPath TrackPath;
typedef struct TrackTriangle TrackTriangle;
typedef struct Tri_02033668 Tri_02033668;
typedef struct UnkIdx_02033a64 UnkIdx_02033a64;
typedef struct UnkObj_02033a64 UnkObj_02033a64;
typedef struct UnkPath_02033a64 UnkPath_02033a64;
typedef struct UnkStruct_02033168 UnkStruct_02033168;
typedef struct VecFx32 VecFx32;
typedef struct Vec_01ffe080 Vec_01ffe080;
typedef struct Vec_020339e8 Vec_020339e8;
typedef struct Vec_02033d10 Vec_02033d10;
typedef struct World_01ffe080_Track_Raycast World_01ffe080_Track_Raycast;
typedef struct World_01ffe3c0 World_01ffe3c0;

typedef enum SurfaceMask {
    SURFACE_GROUND = 1,
    SURFACE_WALL = 2,
    SURFACE_CLASS_2 = 4
} SurfaceMask;

typedef enum PathNodeFlags {
    PATH_NODE_BEND_A = 1,
    PATH_NODE_BEND_B = 2,
    PATH_NODE_STICKY = 4,
    PATH_NODE_HAS_LINK = 8
} PathNodeFlags;

typedef enum ControllerType {
    CONTROLLER_LOCAL_PLAYER = 0,
    CONTROLLER_AI = 1,
    CONTROLLER_REMOTE = 2
} ControllerType;

typedef enum AnimMode {
    ANIM_ONCE = 0,
    ANIM_LOOP = 1,
    ANIM_HOLD = 2
} AnimMode;

struct FileSystemState {
    /* 000 */ u8 isInitialised;
    /* 001 */ u8 isDownloadPlay;  /* boot type 2: no card, every open file is held in memory */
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

struct GridCell {
    /* 000 */ u16 any;  /* 0 = cell is empty */
    /* 002 */ u16 count[3];  /* one list per surface class */
    /* 008 */ const u16 *list[3];  /* triangle indices */
};

struct RayHit {
    /* 000 */ VecFx32 pos;
    /* 00c */ fx32 dist;
    /* 010 */ VecFx32 normal;
    /* 01c */ s32 surface;  /* SurfaceMask bit */
    /* 020 */ s32 section;
    /* 024 */ u16 colour;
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

struct TrackPath {
    /* 000 */ PathNode *nodes;
    /* 004 */ s32 nodeCount;
    /* 008 */ struct { s32 start, count; } *segments;
    /* 00c */ s32 segmentCount;
    /* 010 */ struct { s32 from, to; } *links;
    /* 014 */ s32 linkCount;
};

struct TrackTriangle {
    /* 000 */ u16 v0;  /* indices into Track.vertices: corner and the two edge vectors */
    /* 002 */ u16 e1;
    /* 004 */ u16 e2;
    /* 006 */ s16 normal[3];  /* 1.3.12 */
    /* 00c */ u16 attr;  /* low byte = track section, high byte = surface class */
    /* 00e */ u16 colour;  /* RGB555 baked ground light, tints the racer */
};

struct Vec_02033d10 {
    fx32 x, y, z;
};

struct Tri_02033668 {
    u16 v[3];
    u8 pad6[6];
    u16 attr;
    u8 padE[2];
};

struct List_02033668 {
    u16 n;
    u8 pad2[0x12];
    u16 idx[1];
};

struct Obj_02033668 {
    u8 pad0[0x230];
    VecFx32 *f230;
    u8 pad234[4];
    Tri_02033668 *tris;
    u8 pad23c[8];
    s32 f244[2];
    s32 f24c[2];
    List_02033668 *grid[48][48];
};

struct Vec_020339e8 { s32 x, y, z; };

struct UnkIdx_02033a64 { s32 idx; s32 f4; };

struct UnkPath_02033a64 {
    PathNode *ents;
    s32 n;
    u8 pad8[8];
    UnkIdx_02033a64 *list;
    s32 m;
};

struct UnkObj_02033a64 {
    u8 pad[0x160];
    s32 f160;
    u8 pad164[4];
    FogArea *f168;
    u16 h16c;
    u8 b16e;
    u8 pad16f;
    u16 h170;
    u8 pad172[2];
    s32 f174;
    s32 f178;
    u8 pad17c[0x2658 - 0x17c];
    UnkPath_02033a64 *path;
};

struct UnkStruct_02033168 {
    u8 pad0[0x54];
    void *f54[0x20];
    Drawable *fd4[0x20];
    s32 f154;
    s32 f158;
    u32 *f15c;
};

struct World_01ffe3c0 {
    u8 pad0[0x2654];
    u16 *tri;
};

#ifdef __cplusplus
extern "C" {
#endif

extern s32 data_02106ea8[];
extern s32 sTrackCommonPackageKey[];
extern NameHash sTrackPackageKey;
extern const int kThemeFirstMusic[];
extern u8 data_02106efc[];
extern u8 Track_vtable[];
extern const int kMusicIds[];
extern const char data_02106fa8[];
extern const char data_02106fbc[];
extern const char data_02106fc8[];
extern const char data_02106fe4[];
extern const char data_02106ff0[];
extern const char data_02107000[];
extern const char data_02107010[];
extern const char data_02107018[];
extern const char data_0210701c[];
extern const char data_02107024[];
extern const char data_0210702c[];
extern const char data_02107038[];
extern const char data_02107048[];
extern u8 sTrackTypeHashGuard[];
extern Track *gCollisionTrack;
extern u8 sTrackTypeHash[];

BOOL Track_RaycastCell(Track *o, const GridCell *cell, const VecFx32 *pos, const VecFx32 *spos, const VecFx32 *dir, u32 mask, RayHit *out);
BOOL Track_Raycast(World_01ffe080_Track_Raycast *w, const Vec_01ffe080 *start, const Vec_01ffe080 *dir, s32 a, Hit_01ffe080_Track_Raycast *hit, fx32 len);
void Track_UpdateRay(World_01ffe3c0 *w, Ray_01ffe3c0_Track_UpdateRay *o, u8 force);
s32 Track_ctor(u8 *p0);
BOOL Track_Init(Self_02032468_Track_Init *self, const char *name);
Track *Track_dtor(Track *self);
Track *Track_deletingDtor(Track *self);
void Track_SetVisibleSection(UnkStruct_02033168 *p, s32 sel);
void Track_Update(Track *o);
void Track_Draw(Obj_02033668 *o);
s32 Track_FindNearestPathNode(Track *o, Vec_020339e8 *v);
void Track_FinishPath(UnkObj_02033a64 *o);
void Track_PlayIntroMusic(void);
s32 Track_GetNextPathNode(Track *o, s32 i);
s32 Track_GetPrevPathNode(Track *o, int i);
void Track_AddFogArea(Track *p, Vec_02033d10 *pos, u16 a, u8 b, u16 c, s32 d, s32 e);
void Track_SelectFogArea(s32 p0, s32 p1);
void Track_GetTypeHash(u8 *p0);
void __sinit_Track_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_TRACK_TRACK_H */
