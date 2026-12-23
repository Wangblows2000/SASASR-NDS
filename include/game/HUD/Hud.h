#ifndef GAME_HUD_HUD_H
#define GAME_HUD_HUD_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Graphics/Ui/UiKeyframeBank.h"
#include "engine/Graphics/Ui/UiObjectDefList.h"
#include "engine/Text/UiStringTable.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct BackupChipName BackupChipName;
typedef struct BgScreen BgScreen;
typedef struct Drawable Drawable;
typedef struct Hud Hud;
typedef struct HudBoostLines HudBoostLines;
typedef struct HudElement HudElement;
typedef struct HudElement_vtbl HudElement_vtbl;
typedef struct HudMessage HudMessage;
typedef struct HudMessageQueue HudMessageQueue;
typedef struct HudRainbow HudRainbow;
typedef struct Item_02007af4 Item_02007af4;
typedef struct Mgr_02007af4 Mgr_02007af4;
typedef struct Obj_02006db4 Obj_02006db4;
typedef struct Pair_02007e44 Pair_02007e44;
typedef struct Racer Racer;
typedef struct Statics_020ea714 Statics_020ea714;
typedef struct Sub4c_02006db4 Sub4c_02006db4;
typedef struct UiFileBuffer UiFileBuffer;
typedef struct UiKeyframeBank UiKeyframeBank;
typedef struct UiObjectDefList UiObjectDefList;
typedef struct UiPackage UiPackage;
typedef struct UiStringTable UiStringTable;
typedef struct UiTextSource UiTextSource;
typedef struct UnkStruct_0200711c_Hud_deletingDtor UnkStruct_0200711c_Hud_deletingDtor;

#define HUD_MESSAGE_MAX 4
#define UI_ANIM_OFF             0xfbc94a42
#define UI_ANIMIN_START         0x87ea5032
#define UI_ANIMIN_END           0xd5af5591
#define UI_ANIMOUT_START        0xcf96ea4e
#define UI_ANIMOUT_END          0x06d2f3e6
#define UI_ANIMLOOP_START       0xdf46ac5d
#define UI_ANIMLOOP_END         0x7f6230ee
#define UI_ANIM_START           0x3e3460a8
#define UI_ANIM_STOP            0x86b47265
#define UI_ANIM_END             0xf5fda6b0
#define UI_POS_OFF              0xa82e96e4
#define UI_FADE_SET_OFF         0xd0c9cfcc
#define UI_FADE_SET_START       0xaba3004d
#define UI_FADE_SET_END         0x41fbcf4f
#define UI_ANIM_BEST_START      0xc294600c
#define UI_ANIM_BEST_END        0x63e919ba
#define UI_ANIM_PLUS_START      0x54de029f      /* slower lap */
#define UI_ANIM_PLUS_END        0x6ba3b817
#define UI_ANIM_MINUS_START     0xed7d937d      /* faster lap */
#define UI_ANIM_MINUS_END       0x8cd55edd
#define UI_PAUSE3_IN_END        0x10c9c71a      /* name not decoded */
#define UI_PAUSE3_OUT_END       0x01866cd1      /* name not decoded */
#define UI_ALLSTAR_POSE_OFF     0x5e391a57      /* name not decoded */
#define UI_SCENE_HUD_TOP        0x81b5abbd
#define UI_COUNTDOWN            0x5470613e
#define UI_STATUS_GROUP         0x635df977
#define UI_STATUS_LINE_1        0x1ae50aec
#define UI_STATUS_LINE_2        0xeaf3bad1
#define UI_MESSAGE_GROUP        0x0b8b652e
#define UI_MESSAGE_TEXT         0xaba5b170
#define UI_LAP_TIME_GROUP       0x635b0e5b
#define UI_LAP_TIME_TEXT        0x67eeada2
#define UI_ALLSTAR_OVERLAY_A    0xcbcd81d2      /* control option 2 */
#define UI_ALLSTAR_OVERLAY_B    0x89d577e9      /* control options 0 and 1 */
#define UI_CONTINUE_PROMPT      0x9bcb8d2b
#define UI_GATE_SCORED          0xcf07cd91
#define UI_GATE_INSTRUCTION     0x0a443f70
#define UI_GATE_TEXT            0xa85c06c6
#define UI_REAR_WARNINGS        0x2171f9fc
#define UI_REAR_WARNINGS_2      0x52aca70f
#define UI_PAUSE_HEADER         0x87b8f6a8
#define UI_PAUSE_PANEL_2        0x9bd5b581      /* texts b3c0f266, 272c51a4; second row group ee287c7a */
#define UI_PAUSE_PANEL_3        0x6abd0467      /* texts 4c1f0774, bd1c2a1d, e57d1dc2 */
#define UI_PAUSE_CURSOR         0x32fbc2cf
#define UI_POPUP                0x4835d131      /* confirm and error popup, shared by PauseMenu and NetErrorMenu */
#define UI_POPUP_TITLE          0xed65f608
#define UI_POPUP_MESSAGE        0x9cfb0031
#define UI_POPUP_YES_TEXT       0x84aba7e8
#define UI_POPUP_NO_TEXT        0x4dc048d1
#define UI_POPUP_YES_BUTTON     0xa1572318
#define UI_POPUP_NO_BUTTON      0x5d6fa064
#define CUE_SELECT 0x46987907
#define CUE_BACK   0x9fb7a417
#define CUE_MOVE   0xfb699f5a
#define CUE_321    0x16a53a57
#define CUE_GO     0x1b9358e2

typedef enum HudScreen {
    HUD_SCREEN_TOP = 0,
    HUD_SCREEN_BOTTOM = 1
} HudScreen;

typedef enum HudMessageWho {
    HUD_MESSAGE_NO_NAME = -1
} HudMessageWho;

typedef enum HudMessageState {
    HUD_MESSAGE_IDLE = 0,
    HUD_MESSAGE_ANIM_IN = 1,
    HUD_MESSAGE_SHOWN = 2,
    HUD_MESSAGE_ANIM_OUT = 3
} HudMessageState;

typedef enum PopupState {
    POPUP_HIDDEN = 0,
    POPUP_OPENING = 1,
    POPUP_ACTIVE = 2,
    POPUP_CLOSING = 3
} PopupState;

struct BackupChipName {
    /* 000 */ u32 size;
    /* 004 */ const char *name;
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

struct UiFileBuffer {
    /* 000 */ u8 pad_0[0x4];
    /* 004 */ void *data;  /* 00 */
    /* 008 */ u32 size;
    /* 00c */ void *request;  /* always 0, passed to the empty async hooks 02060f98/02060f9c */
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

struct Statics_020ea714 {
    fx32 pi, full, degToRad, two;
};

struct Item_02007af4 {
    u8 pad0[4];
    u16 mask;   /* 0x4 */
    u8 flag;    /* 0x6 */
};

struct Mgr_02007af4 {
    u8 pad0[0x40];
    s32 n;                  /* 0x40 */
    u8 pad44[4];
    Item_02007af4 **tab;    /* 0x48 */
};

struct Pair_02007e44 {
    u8 a;
    u8 b;
};

struct Sub4c_02006db4 {
    void *owner;      /* 0x00 */
    u8 pad4[0x30];
    s32 f34;
    s32 f38;
    s32 f3c;
    u8 f40;
    u8 f41;
    u8 pad42[2];
    s32 f44;
    UiTextSource l48;
    u8 f50[4];
};

struct Obj_02006db4 {
    void *vtbl;       /* 0x00 */
    bool f4;
    u8 pad5[3];
    s32 f8;
    s16 fc;
    bool fe;
    bool ff;
    bool f10;
    u8 pad11[7];
    void *f18;
    void *f1c;
    void *f20;
    UiTextSource l24;
    u8 f2c[0xc];
    bool f38;
    bool f39;
    s16 f3a;
    s16 f3c;
    u8 pad3e[2];
    s32 f40;
    s32 f44;
    void *f48;
    Sub4c_02006db4 s4c;
    u8 padA0[0x11c - 0xa0];
    s16 f11c;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Pair_02007e44 kMissionRaceCounterFlags;
extern Pair_02007e44 kMissionEliminatorCounterFlags;
extern u8 data_021031bc[];
extern Statics_020ea714 sAngleConstants_Hud;
extern u8 UiTextSource_vtable[];
extern u8 Hud_vtable[];
extern u8 Drawable_vtable[];
extern u32 kCharacterNameTextKeys[];
extern char data_02103274[];
extern char data_02103288[];
extern char data_02103290[];
extern const char data_0210329c[];
extern const char data_021032a4[];
extern const char data_021032ac[];
extern const char data_021032b4[];
extern const char data_021032b8[];
extern const char data_021032c0[];
extern const char data_021032c4[];
extern const char data_021032c8[];
extern const char data_021032cc[];
extern const char data_021032d4[];
extern const char data_021032dc[];
extern char data_021032e4[];
extern char data_021032f8[];
extern char data_02103310[];
extern char data_02103320[];
extern char data_0210333c[];
extern char data_02103358[];
extern char data_02103374[];
extern char data_02103398[];
extern char data_021033b4[];
extern char data_021033d0[];
extern char data_021033f0[];
extern char data_0210340c[];
extern char data_02103430[];
extern char data_02103454[];
extern char data_02103468[];
extern char data_02103480[];
extern HudBoostLines *gHudBoostLines;
extern HudRainbow *gHudRainbow;

void GetLocalizedSpriteName(s32 p0, s32 p1);
Obj_02006db4 *Hud_ctor(Obj_02006db4 *self);
void UiTextSource_dtor(void);
Hud *Hud_dtor(Hud *self);
UnkStruct_0200711c_Hud_deletingDtor *Hud_deletingDtor(UnkStruct_0200711c_Hud_deletingDtor *self);
void Hud_Enter(Hud *self);
void HudElement_Enter(void);
void Hud_SetRacer(u8 *p0, s32 p1);
void Hud_StartCountdown(Hud *self);
void Hud_PauseCountdown(void);
void Hud_ResumeCountdown(void);
void Hud_SetCountdownVisible(s32 p0, s32 p1);
BOOL Hud_ShowStatusMessage(void *self, u32 a, u32 b);
BOOL Hud_HideStatusMessage(void *self);
void Hud_SetUiVisible(void *unused, BOOL on);
void Hud_ShowLapTime(u8 *o, u32 t, u32 best);
void Hud_ShowAllStarOverlay(void);
void Hud_HideAllStarOverlay(void);
void Hud_ShowContinuePrompt(void);
void Hud_HideContinuePrompt(void);
void Hud_SetWrongWay(s32 p0, s32 p1);
void Hud_QueueMessage(s32 p0, s32 p1, s32 p2);
void Hud_QueueNameMessage(s32 p0, s32 p1, s32 p2, s32 p3);
void Hud_ShowGateScored(void);
void Hud_ShowUseRedGates(void);
void Hud_ShowUseYellowGates(void);
void Hud_ShowUseGreenGates(void);
void Hud_ShowUseAnyGate(void);
void Hud_HideGateInstruction(void);
void Hud_NotifyMessage(Hud *s, s32 arg);
void HudElement_OnMessage(void);
void Hud_EnableElements(Hud *s);
void HudElement_unk_02007894(void);
void Hud_HideOverlays(void);
void Hud_ShowScreen(Hud *s, s32 idx);
void Hud_HideScreen(Hud *s, s32 idx);
void Hud_DisableElement(Hud *s, s32 bit);
void Hud_Draw(Hud *o, s32 n);
void HudElement_Draw(void);
void Hud_AddElement(Mgr_02007af4 *m, u32 type, s32 arg);
void Hud_AddMissionElements(void *o, u32 mode);
void Hud_UpdateElements(Hud *s);
void HudMessageQueue_Update(HudMessageQueue *o);
s32 Drawable_GetBounds(void);
s32 Drawable_unk_02008278(void);
void Drawable_DrawAsync(void);
void UiTextSource_GetText(u8 *p0, u8 *p1);
s32 Drawable_deletingDtor(u8 *p0);
s32 Drawable_dtor(u8 *p0);
s32 UiTextSource_deletingDtor(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_HUD_HUD_H */
