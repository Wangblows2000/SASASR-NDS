#include <nitro/types.h>

typedef struct {
    u8 pad0[4];
    u16 mask;   /* 0x4 */
    u8 flag;    /* 0x6 */
} Item_02007af4;

typedef struct {
    u8 pad0[0x40];
    s32 n;                  /* 0x40 */
    u8 pad44[4];
    Item_02007af4 **tab;    /* 0x48 */
} Mgr_02007af4;

typedef struct {
    u8 pad0[0x18];
    u32 kind;
    u8 pad1c[0x28 - 0x1c];
} Ent_02007af4;

typedef struct {
    s32 cur;
    u8 pad4[8];
    Ent_02007af4 *tab;
} G94_02007af4;

extern G94_02007af4 *gTrackTable;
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
extern char data_0210329c[];
extern char data_021032a4[];
extern char data_021032ac[];
extern char data_021032b4[];
extern char data_021032b8[];
extern char data_021032c0[];
extern char data_021032c4[];
extern char data_021032c8[];
extern char data_021032cc[];
extern char data_021032d4[];
extern char data_021032dc[];
extern Item_02007af4 *gHudRainbow;
extern Item_02007af4 *gHudWinStars;
extern Item_02007af4 *gHudBoostLines;

void *_Znwm(u32 size);
Item_02007af4 *HudTimeLimit_ctor(void *p);
Item_02007af4 *HudLapPosition_ctor(void *p, const char *a, const char *b, const char *c, s32 d, s32 e, s32 f, s32 g);
Item_02007af4 *HudRaceTimer_ctor(void *p, const char *a, const char *b, const char *c, s32 d, s32 e, s32 f);
Item_02007af4 *HudBattlePanel_ctor(void *p, const char *a, const char *b, const char *c, const char *d, s32 e, s32 f, s32 g);
Item_02007af4 *HudMissionPanel_ctor(void *p, const char *a, const char *b, s32 c, s32 d, s32 e);
Item_02007af4 *HudEliminatorPanel_ctor(void *p, const char *a, const char *b, const char *c, const char *d, s32 e, s32 f, s32 g);
Item_02007af4 *HudItemPanel_ctor(void *p, s32 a, s32 b);
Item_02007af4 *HudRearWarnings_ctor(void *p);
Item_02007af4 *HudRainbow_ctor(void *p, const char *a);
Item_02007af4 *HudWinStars_ctor(void *p, const char *a);
Item_02007af4 *HudBoostLines_ctor(void *p, const char *a);
Item_02007af4 *HudMinimap_ctor(void *p, const char *a, s32 b);

/* C++ new-expression shape: operator new, then ctor on non-NULL */
#define NEWX(sz, ctor, args) ((p = _Znwm(sz)) != NULL ? ctor args : p)

#pragma thumb on

void Hud_AddElement(Mgr_02007af4 *m, u32 type, s32 arg)
{
    s32 idx = (m->n += 1) - 1;
    Item_02007af4 *p;

    switch (type) {
    case 0:
        m->tab[idx] = NEWX(0x24, HudTimeLimit_ctor, (p));
        m->tab[idx]->flag = 1;
        break;
    case 1:
        m->tab[idx] = NEWX(0x24, HudLapPosition_ctor, (p, data_02103320, data_0210333c, data_02103358, 0, 0xbc000, 0xe000, arg));
        m->tab[idx]->flag = 0;
        break;
    case 2:
        m->tab[idx] = NEWX(0x24, HudRaceTimer_ctor, (p, data_02103374, data_02103398, data_021033b4, 0, 0x2000, 0xc5000));
        m->tab[idx]->flag = 1;
        break;
    case 3:
        m->tab[idx] = NEWX(0x28, HudBattlePanel_ctor, (p, data_021033d0, data_02103398, data_021033f0, data_021033b4, 0, 0x4000, 0xc6000));
        m->tab[idx]->flag = 1;
        break;
    case 4:
        m->tab[idx] = NEWX(0x1c, HudMissionPanel_ctor, (p, data_0210340c, data_02103398, 0, 0x4000, 0xc5000));
        m->tab[idx]->flag = 1;
        break;
    case 5:
        m->tab[idx] = NEWX(0x1c, HudEliminatorPanel_ctor, (p, data_02103430, data_02103398, data_021033f0, data_021033b4, 0, 0x4000, 0xc6000));
        m->tab[idx]->flag = 1;
        break;
    case 7:
        m->tab[idx] = NEWX(0x68, HudItemPanel_ctor, (p, 0, 0));
        m->tab[idx]->flag = 0;
        break;
    case 9:
        m->tab[idx] = NEWX(0x54, HudRearWarnings_ctor, (p));
        m->tab[idx]->flag = 0;
        break;
    case 10:
        p = NEWX(0x40, HudRainbow_ctor, (p, data_02103454));
        {
            Item_02007af4 **t = &m->tab[idx];
            gHudRainbow = p; *t = p;
        }
        m->tab[idx]->flag = 0;
        break;
    case 11:
        p = NEWX(0x2a0, HudWinStars_ctor, (p, data_02103468));
        {
            Item_02007af4 **t = &m->tab[idx];
            gHudWinStars = p; *t = p;
        }
        m->tab[idx]->flag = 0;
        break;
    case 12:
        p = NEWX(0x44, HudBoostLines_ctor, (p, data_02103480));
        {
            Item_02007af4 **t = &m->tab[idx];
            gHudBoostLines = p; *t = p;
        }
        m->tab[idx]->flag = 0;
        break;
    case 8:
        switch (gTrackTable->tab[gTrackTable->cur].kind) {
        case 1:
            m->tab[idx] = NEWX(0x50, HudMinimap_ctor, (p, data_0210329c, 0));
            break;
        case 6:
            m->tab[idx] = NEWX(0x50, HudMinimap_ctor, (p, data_021032a4, 0));
            break;
        case 5:
            m->tab[idx] = NEWX(0x50, HudMinimap_ctor, (p, data_021032ac, 0));
            break;
        case 4:
            m->tab[idx] = NEWX(0x50, HudMinimap_ctor, (p, data_021032b4, 0));
            break;
        case 3:
            m->tab[idx] = NEWX(0x50, HudMinimap_ctor, (p, data_021032b8, 0));
            break;
        case 7:
            m->tab[idx] = NEWX(0x50, HudMinimap_ctor, (p, data_021032c0, 0));
            break;
        case 2:
            m->tab[idx] = NEWX(0x50, HudMinimap_ctor, (p, data_021032c4, 0));
            break;
        case 0:
            m->tab[idx] = NEWX(0x50, HudMinimap_ctor, (p, data_021032c8, 0));
            break;
        case 8:
            m->tab[idx] = NEWX(0x50, HudMinimap_ctor, (p, data_021032cc, 1));
            break;
        case 9:
            m->tab[idx] = NEWX(0x50, HudMinimap_ctor, (p, data_021032d4, 1));
            break;
        case 10:
            m->tab[idx] = NEWX(0x50, HudMinimap_ctor, (p, data_021032dc, 1));
            break;
        default:
            m->tab[idx] = NEWX(0x50, HudMinimap_ctor, (p, data_021032c8, 0));
            break;
        }
        m->tab[idx]->flag = 1;
        break;
    }
    m->tab[idx]->mask = 1 << type;
}

#pragma thumb reset
