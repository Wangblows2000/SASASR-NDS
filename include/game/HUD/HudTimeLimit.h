#ifndef GAME_HUD_HUDTIMELIMIT_H
#define GAME_HUD_HUDTIMELIMIT_H

#include <nitro/types.h>
#include "base.h"
#include "game/HUD/Hud.h"

typedef struct HudElement HudElement;
typedef struct HudElement_vtbl HudElement_vtbl;
typedef struct HudTimeLimit HudTimeLimit;
typedef struct Racer Racer;
typedef struct UiObject UiObject;
typedef struct UiTextSource UiTextSource;
typedef struct UnkStruct_0200bc24_HudTimeLimit_Update UnkStruct_0200bc24_HudTimeLimit_Update;

typedef enum HudTimeSource {
    TIME_SOURCE_CURRENT_LAP = 0,
    TIME_SOURCE_TOTAL = 1,
    TIME_SOURCE_BEST_LAP = 2
} HudTimeSource;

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

struct HudTimeLimit {
    /* 000 */ HudElement base;
    /* 008 */ u32 framesLeft;  /* Race+7c4, at most 0xea24 (999 s); -1 = none yet */
    /* 00c */ UiTextSource textSource;
    /* 014 */ char text [8];  /* seconds left, "%d", rounded up */
    /* 01c */ UiObject *uiObject;  /* UI key 0xc60fe87a */
    /* 020 */ u8 isActive;  /* racing, not paused and time left: the UI object is shown */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 HudTimeLimit_vtable[];
extern char data_02103998[];

HudTimeLimit *HudTimeLimit_ctor(HudTimeLimit *p);
s32 HudTimeLimit_dtor(u8 *p0);
s32 HudTimeLimit_deletingDtor(u8 *p0);
void HudTimeLimit_Enter(void);
void HudTimeLimit_Exit(void);
void HudTimeLimit_unk_0200bc1c(void);
void HudTimeLimit_unk_0200bc20(void);
void HudTimeLimit_Update(UnkStruct_0200bc24_HudTimeLimit_Update *s);
void HudTimeLimit_Draw(void);
void HudTimeLimit_Show(void);
void HudTimeLimit_Hide(void);
void HudTimeLimit_OnMessage(s32 p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* GAME_HUD_HUDTIMELIMIT_H */
