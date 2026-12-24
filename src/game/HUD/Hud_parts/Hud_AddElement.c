#include <nitro/types.h>
#include "game/HUD/Hud.h"
#include "game/HUD/HudBattlePanel.h"
#include "game/HUD/HudBoostLines.h"
#include "game/HUD/HudEliminatorPanel.h"
#include "game/HUD/HudItemPanel.h"
#include "game/HUD/HudLapPosition.h"
#include "game/HUD/HudMinimap.h"
#include "game/HUD/HudMissionPanel.h"
#include "game/HUD/HudRaceTimer.h"
#include "game/HUD/HudRainbow.h"
#include "game/HUD/HudRearWarnings.h"
#include "game/HUD/HudTimeLimit.h"
#include "game/HUD/HudWinStars.h"
#include "game/Race/GameMode.h"
#include "game/Racer/Racer.h"

typedef struct Ent_02007af4 Ent_02007af4;
typedef struct G94_02007af4 G94_02007af4;

struct Ent_02007af4 {
    u8 pad0[0x18];
    u32 kind;
    u8 pad1c[0x28 - 0x1c];
};

struct G94_02007af4 {
    s32 cur;
    u8 pad4[8];
    Ent_02007af4 *tab;
};

void *_Znwm(u32 size);

/* C++ new-expression shape: operator new, then ctor on non-NULL */
#define NEWX(sz, ctor, args) ((p = _Znwm(sz)) != NULL ? ctor args : p)

/* Places on the upper screen. A television hides the rim of the picture, so on the Dreamcast both
 * stay 24 pixels of the 640 away from the sides and 20 of the 480 from the top. */
#ifdef PLATFORM_DC
#define LAP_X 0xb6000
#define LAP_Y 0x14000
#define ITEM_X 0x9000
#define ITEM_Y 0x8000
#else
#define LAP_X 0xbc000
#define LAP_Y 0xe000
#define ITEM_X 0
#define ITEM_Y 0
#endif

#pragma thumb on

void Hud_AddElement(Mgr_02007af4 *m, u32 type, s32 arg)
{
    s32 idx = (m->n += 1) - 1;
    Item_02007af4 *p;

#ifdef PLATFORM_DC
    m->tab[idx] = NULL;     /* the constructors load files, and frames are drawn meanwhile */
#endif
    switch (type) {
    case 0:
        m->tab[idx] = NEWX(0x24, ((Item_02007af4 * (*)(void *))HudTimeLimit_ctor), (p));
        m->tab[idx]->flag = 1;
        break;
    case 1:
        m->tab[idx] = NEWX(0x24, ((Item_02007af4 * (*)(void *, const char *, const char *, const char *, s32, s32, s32, s32))HudLapPosition_ctor), (p, data_02103320, data_0210333c, data_02103358, 0, LAP_X, LAP_Y, arg));
        m->tab[idx]->flag = 0;
        break;
    case 2:
        m->tab[idx] = NEWX(0x24, ((Item_02007af4 * (*)(void *, const char *, const char *, const char *, s32, s32, s32))HudRaceTimer_ctor), (p, data_02103374, data_02103398, data_021033b4, 0, 0x2000, 0xc5000));
        m->tab[idx]->flag = 1;
        break;
    case 3:
        m->tab[idx] = NEWX(0x28, ((Item_02007af4 * (*)(void *, const char *, const char *, const char *, const char *, s32, s32, s32))HudBattlePanel_ctor), (p, data_021033d0, data_02103398, data_021033f0, data_021033b4, 0, 0x4000, 0xc6000));
        m->tab[idx]->flag = 1;
        break;
    case 4:
        m->tab[idx] = NEWX(0x1c, ((Item_02007af4 * (*)(void *, const char *, const char *, s32, s32, s32))HudMissionPanel_ctor), (p, data_0210340c, data_02103398, 0, 0x4000, 0xc5000));
        m->tab[idx]->flag = 1;
        break;
    case 5:
        m->tab[idx] = NEWX(0x1c, ((Item_02007af4 * (*)(void *, const char *, const char *, const char *, const char *, s32, s32, s32))HudEliminatorPanel_ctor), (p, data_02103430, data_02103398, data_021033f0, data_021033b4, 0, 0x4000, 0xc6000));
        m->tab[idx]->flag = 1;
        break;
    case 7:
        m->tab[idx] = NEWX(0x68, ((Item_02007af4 * (*)(void *, s32, s32))HudItemPanel_ctor), (p, ITEM_X, ITEM_Y));
        m->tab[idx]->flag = 0;
        break;
    case 9:
        m->tab[idx] = NEWX(0x54, ((Item_02007af4 * (*)(void *))HudRearWarnings_ctor), (p));
        m->tab[idx]->flag = 0;
        break;
    case 10:
        p = NEWX(0x40, ((Item_02007af4 * (*)(void *, const char *))HudRainbow_ctor), (p, data_02103454));
        {
            Item_02007af4 **t = &m->tab[idx];
            (*(Item_02007af4 * *)&gHudRainbow) = p; *t = p;
        }
        m->tab[idx]->flag = 0;
        break;
    case 11:
        p = NEWX(0x2a0, ((Item_02007af4 * (*)(void *, const char *))HudWinStars_ctor), (p, data_02103468));
        {
            Item_02007af4 **t = &m->tab[idx];
            (*(Item_02007af4 * *)&gHudWinStars) = p; *t = p;
        }
        m->tab[idx]->flag = 0;
        break;
    case 12:
        p = NEWX(0x44, ((Item_02007af4 * (*)(void *, const char *))HudBoostLines_ctor), (p, data_02103480));
        {
            Item_02007af4 **t = &m->tab[idx];
            (*(Item_02007af4 * *)&gHudBoostLines) = p; *t = p;
        }
        m->tab[idx]->flag = 0;
        break;
    case 8:
        switch ((*(G94_02007af4 * *)&gTrackTable)->tab[(*(G94_02007af4 * *)&gTrackTable)->cur].kind) {
        case 1:
            m->tab[idx] = NEWX(0x50, ((Item_02007af4 * (*)(void *, const char *, s32))HudMinimap_ctor), (p, ((char *)data_0210329c), 0));
            break;
        case 6:
            m->tab[idx] = NEWX(0x50, ((Item_02007af4 * (*)(void *, const char *, s32))HudMinimap_ctor), (p, ((char *)data_021032a4), 0));
            break;
        case 5:
            m->tab[idx] = NEWX(0x50, ((Item_02007af4 * (*)(void *, const char *, s32))HudMinimap_ctor), (p, ((char *)data_021032ac), 0));
            break;
        case 4:
            m->tab[idx] = NEWX(0x50, ((Item_02007af4 * (*)(void *, const char *, s32))HudMinimap_ctor), (p, ((char *)data_021032b4), 0));
            break;
        case 3:
            m->tab[idx] = NEWX(0x50, ((Item_02007af4 * (*)(void *, const char *, s32))HudMinimap_ctor), (p, ((char *)data_021032b8), 0));
            break;
        case 7:
            m->tab[idx] = NEWX(0x50, ((Item_02007af4 * (*)(void *, const char *, s32))HudMinimap_ctor), (p, ((char *)data_021032c0), 0));
            break;
        case 2:
            m->tab[idx] = NEWX(0x50, ((Item_02007af4 * (*)(void *, const char *, s32))HudMinimap_ctor), (p, ((char *)data_021032c4), 0));
            break;
        case 0:
            m->tab[idx] = NEWX(0x50, ((Item_02007af4 * (*)(void *, const char *, s32))HudMinimap_ctor), (p, ((char *)data_021032c8), 0));
            break;
        case 8:
            m->tab[idx] = NEWX(0x50, ((Item_02007af4 * (*)(void *, const char *, s32))HudMinimap_ctor), (p, ((char *)data_021032cc), 1));
            break;
        case 9:
            m->tab[idx] = NEWX(0x50, ((Item_02007af4 * (*)(void *, const char *, s32))HudMinimap_ctor), (p, ((char *)data_021032d4), 1));
            break;
        case 10:
            m->tab[idx] = NEWX(0x50, ((Item_02007af4 * (*)(void *, const char *, s32))HudMinimap_ctor), (p, ((char *)data_021032dc), 1));
            break;
        default:
            m->tab[idx] = NEWX(0x50, ((Item_02007af4 * (*)(void *, const char *, s32))HudMinimap_ctor), (p, ((char *)data_021032c8), 0));
            break;
        }
        m->tab[idx]->flag = 1;
        break;
    }
    m->tab[idx]->mask = 1 << type;
}

#pragma thumb reset
