/* One HUD per view in a two-player race.
 *
 * The HUD classes of the game know one player. Player 2 gets a second set of them: its own Hud with
 * its own elements, and its own copy of the message scene. The globals that name the current HUD
 * are exchanged while code of player 2 runs (LocalPlayer_Enter does it), so the original code
 * reaches the right one. The sprites of each player are collected apart and placed in the player's
 * half of the picture by gfx2d_layout.c. */
#ifndef LOCAL_HUD_H
#define LOCAL_HUD_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

void LocalHud_Init(void *racer2);                 /* after the first HUD was set up */
void LocalHud_Shutdown(void);
void LocalHud_UpdateScene(void);                  /* the messages of player 2, every game step */
void LocalHud_ShowPlace(int player, s32 place);   /* finish sign in the view of a player */
BOOL LocalHud_DrawScenes(s32 list);               /* FALSE: one picture, draw as usual */
BOOL LocalHud_Draw(void *hud, s32 steps);         /* sprites of both players; FALSE: draw as usual */
void LocalHud_KeepView(int player);               /* after the 3D view of a player was drawn */
int LocalHud_Select(int player);                  /* returns the player selected before */

/* For calls that come from the race as a whole and concern both players. */
BOOL LocalHud_BeginSecond(void);
void LocalHud_EndSecond(void);
#define LOCAL_SECOND_HUD(call)          \
    do {                                \
        if (LocalHud_BeginSecond()) {   \
            call;                       \
            LocalHud_EndSecond();       \
        }                               \
    } while (0)

#ifdef __cplusplus
}
#endif
#endif /* LOCAL_HUD_H */
