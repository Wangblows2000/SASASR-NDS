/* Local two-player play: takes the place of the wireless and Wi-Fi links of the original.
 * Player 0 uses controller port 1 and player 1 controller port 2. Both are human racers on this
 * console; the session, the lobby records and the race rules are the original ones. */
#ifndef LOCAL_SESSION_H
#define LOCAL_SESSION_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

#define LOCAL_PLAYERS 2

/* What a per-player HUD needs. Refreshed once per frame while a two-player race runs. Lengths of
 * time are in frames of 1/60 s, fractions are fx32 with 0x1000 = 1. */
typedef struct LocalHudState {
    u8 active;          /* the record is valid */
    u8 position;        /* race position, 1 = first */
    u8 racerCount;
    u8 lap;             /* current lap, from 1 */
    u8 lapCount;
    u8 finished;
    u8 eliminated;
    u8 wrongWay;
    u8 health;          /* battle: hearts left */
    u8 allStarReady;
    u8 allStarActive;
    u8 character;
    s32 itemType;       /* item in hand, -1 = none (same numbers as the original HUD) */
    s32 itemCount;
    s32 raceTime;
    s32 timer;          /* time left in eliminator and after the first finisher, 0 = none */
    s32 boostTimer;
    s32 allStarEnergy;  /* 0..10000 */
    s32 fade;           /* white or black cover of the view while respawning, fx32 0..1 */
    u8 fadeToBlack;
    float viewX, viewY, viewW, viewH; /* view of the player in 640x480 output pixels */
} LocalHudState;

/* --- session ------------------------------------------------------------------------------- */
BOOL LocalSession_IsActive(void);                 /* a local game (lobby, race, results) is open */
BOOL LocalSession_IsRace(void);                   /* two human racers are on the track */
u32 LocalSession_RedirectScript(u32 scriptKey);   /* menus of the wireless modes -> local lobby */
void LocalSession_OnRacerAdded(void);             /* after ScriptRace_AddRacer */
BOOL LocalSession_AreHumansFinished(void);
int LocalSession_BestHuman(void);                 /* entry of the result list that earns the miles */
const char *LocalSession_ComputerName(u32 index); /* name for an entry of the result list without one, or NULL */
void *LocalSession_GetWinner(void);               /* the human racer in first place, or NULL */
BOOL LocalMode_UpdateEliminator(void *mode);      /* rules for two humans; FALSE = no local race */
BOOL LocalMode_TimeOutEliminator(void *mode);
BOOL LocalMode_UpdateBattle(void *mode);
BOOL LocalMode_IsRaceOver(void);
void LocalMode_SendResults(void);

/* --- input --------------------------------------------------------------------------------- */
void LocalSession_UpdatePads(void);               /* after Pad_Update(gPad) */

/* While the code of a human racer runs, gPad, gRace->cameras and gScreenFade are those of its
 * player, so the original "is this the local racer" checks hold for both. */
typedef struct LocalContext {
    void *pad, *cameras, *fade;
    s8 player, hud;
    u8 changed;
} LocalContext;
void LocalPlayer_Enter(LocalContext *saved, const void *racer);
void LocalPlayer_Leave(const LocalContext *saved);
BOOL LocalPlayer_InRacer(void);                   /* the code of a human racer is running */
int LocalPlayer_Current(void);                    /* 0 or 1, 0 outside of racer code (e.g. for rumble) */

/* --- cameras and views ------------------------------------------------------------------------ */
void LocalSplit_Init(void);
void LocalSplit_Shutdown(void);
void LocalSplit_UpdateCamera(void);
BOOL LocalSplit_IsSplit(void);
BOOL LocalSplit_IsViewed(const void *racer);      /* target of one of the two cameras */
const s32 *LocalSplit_GetSecondEye(void);         /* fx32 x, y, z of camera 2, NULL = one camera */
void LocalSplit_Draw(void *renderList, s32 steps);

/* Set by LocalSplit_Draw, read by RenderList_Draw, Display_UpdateProjection and the skydome. */
extern u8 gLocalView;                             /* 0 full screen, 1 upper, 2 lower half */
extern u8 gLocalFirstLayer, gLocalLastLayer;
s32 LocalSplit_StepsFor(void *drawable, s32 steps); /* animation steps, once per frame */
void LocalSplit_Projection(s32 *sine, s32 *cosine, s32 *aspect);

const LocalHudState *LocalSession_GetHud(int player); /* player 0 or 1 */

#ifdef __cplusplus
}
/* One line at the top of a function with several exits. */
struct LocalPlayerScope {
    LocalContext saved;
    LocalPlayerScope(const void *racer) { LocalPlayer_Enter(&saved, racer); }
    ~LocalPlayerScope() { LocalPlayer_Leave(&saved); }
};
#endif
#endif /* LOCAL_SESSION_H */
