#ifndef GAME_RESULTS_RESULTSPANEL_H
#define GAME_RESULTS_RESULTSPANEL_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct AnimatedSprite AnimatedSprite;
typedef struct LapTimesPanel LapTimesPanel;
typedef struct Obj_0200d674_LapTimesPanel_Show Obj_0200d674_LapTimesPanel_Show;
typedef struct Obj_0200d8b8 Obj_0200d8b8;
typedef struct Racer Racer;
typedef struct ResultsPanel ResultsPanel;
typedef struct ResultsPanelEntry ResultsPanelEntry;
typedef struct Sprite Sprite;
typedef struct Statics_020ea774 Statics_020ea774;
typedef struct UnkObj_0200d754 UnkObj_0200d754;
typedef struct UnkStruct_0200d418 UnkStruct_0200d418;
typedef struct UnkStruct_0200d458_LapTimesPanel_Load UnkStruct_0200d458_LapTimesPanel_Load;
typedef struct UnkStruct_0200d754 UnkStruct_0200d754;
typedef struct UnkStruct_0200d814_Obj UnkStruct_0200d814_Obj;
typedef struct UnkStruct_0200dcf4_ResultsPanel_Update UnkStruct_0200dcf4_ResultsPanel_Update;

typedef enum ResultsPanelState {
    RESULTS_PANEL_CLOSED = 0,
    RESULTS_PANEL_BANNER = 1,
    RESULTS_PANEL_WAIT_RACERS = 2,
    RESULTS_PANEL_WAIT_INPUT = 3,
    RESULTS_PANEL_FADE_OUT = 4,
    RESULTS_PANEL_GAME_OVER = 5
} ResultsPanelState;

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

struct Statics_020ea774 {
    fx32 two, full, degToRad, pi;
};

struct UnkObj_0200d754 {
    void (**vt)(struct UnkObj_0200d754 *);
};

struct UnkStruct_0200d754 {
    u8 active;
    u8 pad1[3];
    u32 count;
    u8 pad8[0x20];
    UnkObj_0200d754 *f28;
    UnkObj_0200d754 *f2c[5];
    UnkObj_0200d754 *f40[5];
    UnkObj_0200d754 *f54[8];
    UnkObj_0200d754 *f74[5][8];
};

struct UnkStruct_0200d418 {
    u8 f0;
    u8 pad1[0x27];
    s32 f28;
    s32 f2c[5];
    s32 f40[5];
    s32 f54[8];
    s32 f74[5][8];
};

struct Obj_0200d8b8 {
    void *vt;
    u8 f4;
    s32 f8;
    s16 fc;
    u8 fe;
    u8 ff;
    void *f10;
    ResultsPanelEntry ents[6];
    ResultsPanelEntry *ptrs[6];
    u8 pad8c[0x98 - 0x8c];
    s32 f98;
    s32 f9c;
    u8 pada0[0xb0 - 0xa0];
    void *fb0;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Statics_020ea774 sAngleConstants_ResultsPanel;
extern u8 kResultsGlyphWidths[];
extern u32 kResultsPlaceTextures[];
extern const char *kGameOverSpriteNames[];
extern u8 ResultsPanel_vtable[];
extern char data_02103c18[];
extern char data_02103c38[];
extern char data_02103c60[];
extern char data_02103c70[];

void ShellSort(char *base, u32 n, u32 size, s32 (*cmp)(const void *, const void *));
void LapTimesPanel_ctor(UnkStruct_0200d418 *p);
void LapTimesPanel_Load(UnkStruct_0200d458_LapTimesPanel_Load *self);
void LapTimesPanel_dtor(LapTimesPanel *p);
void LapTimesPanel_Show(Obj_0200d674_LapTimesPanel_Show *o);
void LapTimesPanel_Hide(UnkStruct_0200d754 *p);
void LapTimesPanel_Draw(LapTimesPanel *p);
void LapTimesPanel_SetTimeDigits(void *self, u32 t, UnkStruct_0200d814_Obj **digits);
Obj_0200d8b8 *ResultsPanel_ctor(Obj_0200d8b8 *o);
ResultsPanel *ResultsPanel_dtor(ResultsPanel *p);
ResultsPanel *ResultsPanel_deletingDtor(ResultsPanel *p);
void ResultsPanel_Open(ResultsPanel *self, u32 mode);
void ResultsPanel_Update(UnkStruct_0200dcf4_ResultsPanel_Update *o, s32 flag);
void ResultsPanel_SortRacers(ResultsPanel *p, s32 n);
s32 ResultsPanel_CompareRaceTime(u8 *p0, u8 *p1);
void ResultsPanel_Draw(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_RESULTS_RESULTSPANEL_H */
