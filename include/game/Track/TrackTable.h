#ifndef GAME_TRACK_TRACKTABLE_H
#define GAME_TRACK_TRACKTABLE_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Ent12_020343c8 Ent12_020343c8;
typedef struct Ent28_020343c8 Ent28_020343c8;
typedef struct Ent_02034340 Ent_02034340;
typedef struct Obj_020343c8 Obj_020343c8;
typedef struct Params_02034340 Params_02034340;
typedef struct Tbl_020344d8_TrackTable_AddTrack Tbl_020344d8_TrackTable_AddTrack;
typedef struct TrackInfo TrackInfo;
typedef struct TrackInfoMapEntry TrackInfoMapEntry;
typedef struct TrackNameMapEntry TrackNameMapEntry;
typedef struct TrackTable TrackTable;
typedef struct TracksideCamera TracksideCamera;
typedef struct UnkStruct_02034340 UnkStruct_02034340;

typedef enum TrackTheme {
    TRACK_THEME_SSH = 0,
    TRACK_THEME_BILLYH = 1,
    TRACK_THEME_SMB = 2,
    TRACK_THEME_JSRF = 3,
    TRACK_THEME_CP = 4,
    TRACK_THEME_FINALF = 5,
    TRACK_THEME_HOTD = 6,
    TRACK_THEME_SDA = 7,
    TRACK_THEME_SMBA = 8,
    TRACK_THEME_SSHA = 9,
    TRACK_THEME_HOTDA = 10
} TrackTheme;

struct TrackInfo {
    /* 000 */ char name [0x14];  /* folder below Tracks */
    /* 014 */ s32 theme;
    /* 018 */ s32 difficulty;  /* 0 easy, 1 medium, 2 hard */
    /* 01c */ s32 trackIndex;  /* 0..23, -1 = none */
    /* 020 */ u8 isArena;
};

struct TrackTable {
    /* 000 */ s32 current;  /* index into infos */
    /* 004 */ struct { s32 count, capacity; TrackInfoMapEntry *entries; } infos;  /* sorted by key */
    /* 010 */ struct { s32 count, capacity; TrackNameMapEntry *entries; } names;  /* sorted by hash */
    /* 01c */ char **folderNames;
    /* 020 */ s32 folderCount;
};

struct TracksideCamera {
    /* 000 */ u8 pad_0[0x4];
    /* 004 */ void *unk_4;
    /* 008 */ u8 needsReset;  /* 1 at creation and by Reset */
    /* 009 */ u8 isTour;  /* 1 = tour of the track in the intro, 0 = follow the target */
    /* 00a */ u8 pad_a[0x2];
    /* 00c */ s32 pathNode;  /* tour: node the view moves along */
    /* 010 */ s32 framesLeft;  /* tour: frames until the next position, random 180..299 */
    /* 014 */ fx32 tourDistance;  /* tour: distance from pathNode, +2.0 per frame */
    /* 018 */ s32 trackSection;  /* from the ray down at the look-at point; slot 4 result */
    /* 01c */ s32 cameraIndex;  /* index in Race::cameraPoints, -1 = none yet */
    /* 020 */ fx32 fov;
    /* 024 */ fx32 fovVelocity;
};

struct Params_02034340 {
    u8 f0[0x24];
};

struct Ent_02034340 {
    u32 key;
    Params_02034340 p;
};

struct UnkStruct_02034340 {
    s32 f0;
    s32 count;
    u8 pad8[4];
    Ent_02034340 *entries;
};

struct Ent12_020343c8 { u32 key; u32 f4; u32 f8; };

struct Ent28_020343c8 { u32 key; u8 f4[0x24]; };

struct Obj_020343c8 {
    s32 cur;
    u32 n28;
    u8 pad8[4];
    Ent28_020343c8 *tab28;
    u32 n12;
    u8 pad14[4];
    Ent12_020343c8 *tab12;
};

#ifdef __cplusplus
extern "C" {
#endif

extern char data_02107050[];
extern char data_0210705c[];
extern char data_02107068[];
extern char data_02107074[];
extern char data_02107080[];
extern char data_02107088[];
extern char data_02107090[];
extern char data_02107098[];
extern char data_021070a4[];
extern char data_021070ac[];
extern char data_021070b8[];
extern char data_021070c4[];
extern char data_021070d0[];
extern char data_021070d8[];
extern char data_021070e4[];
extern char data_021070ec[];
extern char data_021070f8[];
extern char data_02107104[];
extern char data_02107110[];
extern char data_0210711c[];
extern char data_02107128[];
extern char data_02107134[];
extern char data_02107140[];
extern char data_0210714c[];
extern char data_02107158[];
extern char data_02107168[];
extern char data_02107174[];
extern const char data_02107188[];
extern const char data_02107190[];
extern const char data_0210719c[];
extern char data_021071a4[];

TrackInfo *TrackInfo_ctor(TrackInfo *p, const char *name, s32 a, s32 b, s32 c, u8 d);
TrackTable *TrackTable_ctor(TrackTable *o);
s32 TrackInfoMap_ctor(u8 *p0, s32 p1);
s32 TrackNameMap_ctor(u8 *p0, s32 p1);
void TrackTable_ScanTrackFolders(TrackTable *self);
void *TrackTable_LoadTrack(UnkStruct_02034340 *t, u16 a, u16 b);
void *TrackTable_LoadTrackByName(Obj_020343c8 *o, const char *name);
void TrackTable_AddTrack(Tbl_020344d8_TrackTable_AddTrack *t, const TrackInfo *r);
void TrackInfoMapEntry_ctor(u8 *p0);
void TrackNameMapEntry_ctor(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_TRACK_TRACKTABLE_H */
