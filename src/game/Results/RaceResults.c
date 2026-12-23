#include <nitro/types.h>
#include "game/Results/RaceResults.h"
#include "game/Menu/FrontEnd.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Menu/ScriptRace.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetSession.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/os/os_printf.h"

#pragma thumb on

u8 RaceResults_GetPointsForRank(u32 a, u32 b) {
    if (a < 2 || a > 6) {
        return 0;
    }
    if (b >= a) {
        return 0;
    }
    return kRacePoints[(u8)(a - 2)][b];
}

#pragma thumb reset

/* 4 (id, value) pairs + enable flag (used by RaceResults_AddWinPlayer..RaceResults_AddWin). */

#pragma thumb on

BOOL RaceResults_AddWinPlayer(RaceResults *p, u32 id) {
    u8 i;
    for (i = 0; i < 4; i++) {
        if (id == p->winSlots[i].netPlayer || id == (u32)-1) {
            return FALSE;
        }
    }
    for (i = 0; i < 4; i++) {
        if (p->winSlots[i].netPlayer == (u32)-1) {
            u8 *obj;
            p->winSlots[i].netPlayer = id;
            p->winSlots[i].wins = 0;
            obj = NULL;
            if (gFrontEnd != NULL) {
                obj = (u8 *)FrontEnd_GetPlayerData(gFrontEnd, p->winSlots[i].netPlayer, 1);
            }
            if (obj != NULL) {
                *(u32 *)(obj + 0x14) = p->winSlots[i].wins;
            }
            return TRUE;
        }
    }
    return FALSE;
}

#pragma thumb reset

/* 4 (id, value) pairs + enable flag (used by RaceResults_AddWinPlayer..RaceResults_AddWin). */

#pragma thumb on

BOOL RaceResults_RemoveWinPlayer(RaceResults *p, u32 id) {
    u8 i;
    if (!p->winsEnabled) {
        return FALSE;
    }
    for (i = 0; i < 4; i++) {
        if (id == p->winSlots[i].netPlayer) {
            if (p->winSlots[i].netPlayer != (u32)-1) {
                u8 *obj = NULL;
                if (gFrontEnd != NULL) {
                    obj = (u8 *)FrontEnd_GetPlayerData(gFrontEnd, p->winSlots[i].netPlayer, 1);
                }
                p->winSlots[i].netPlayer = (u32)-1;
                p->winSlots[i].wins = 0;
                if (obj != NULL) {
                    *(u32 *)(obj + 0x14) = p->winSlots[i].wins;
                }
            }
            return TRUE;
        }
    }
    return FALSE;
}

#pragma thumb reset

/* 4 (id, value) pairs + enable flag (used by RaceResults_AddWinPlayer..RaceResults_AddWin). */

#pragma thumb on

u32 RaceResults_GetWins(RaceResults *p, u32 id) {
    u8 i;
    for (i = 0; i < 4; i++) {
        if (id == p->winSlots[i].netPlayer) {
            return p->winSlots[i].wins;
        }
    }
    return 0;
}

#pragma thumb reset

/* 4 (id, value) pairs + enable flag (used by RaceResults_AddWinPlayer..RaceResults_AddWin). */

#pragma thumb on

BOOL RaceResults_SetWins(RaceResults *p, u32 id, u32 val) {
    u8 i;
    for (i = 0; i < 4; i++) {
        if (id == p->winSlots[i].netPlayer) {
            u8 *obj;
            p->winSlots[i].wins = val;
            obj = NULL;
            if (gFrontEnd != NULL) {
                obj = (u8 *)FrontEnd_GetPlayerData(gFrontEnd, id, 1);
            }
            if (obj != NULL) {
                *(u32 *)(obj + 0x14) = p->winSlots[i].wins;
            }
            return TRUE;
        }
    }
    return FALSE;
}

#pragma thumb reset

/* 4 (id, value) pairs + enable flag (used by RaceResults_AddWinPlayer..RaceResults_AddWin). */

#pragma thumb on

s32 RaceResults_GetWinRank(RaceResults *p, u32 id) {
    u32 val; u8 i; s32 count;
    count = 0;
    val = (u32)-1;
    for (i = 0; i < 4; i++) {
        if (id == p->winSlots[i].netPlayer) {
            val = p->winSlots[i].wins;
            count++;
        } else if (p->winSlots[i].netPlayer != (u32)-1) {
            count++;
        }
    }
    if (val == (u32)-1) {
        return count;
    }
    for (i = 0; i < 4; i++) {
        if (p->winSlots[i].netPlayer != (u32)-1 && p->winSlots[i].wins <= val) {
            count--;
        }
    }
    return count;
}

#pragma thumb reset

/* 4 (id, value) pairs + enable flag (used by RaceResults_AddWinPlayer..RaceResults_AddWin). */

#pragma thumb on

BOOL RaceResults_AddWin(RaceResults *p, u32 id) {
    u8 i;
    for (i = 0; i < 4; i++) {
        if (id == p->winSlots[i].netPlayer) {
            u8 *obj;
            p->winSlots[i].wins++;
            obj = NULL;
            if (gFrontEnd != NULL) {
                obj = (u8 *)FrontEnd_GetPlayerData(gFrontEnd, id, 1);
            }
            if (obj != NULL) {
                *(u32 *)(obj + 0x14) = p->winSlots[i].wins;
            }
            return TRUE;
        }
    }
    return FALSE;
}

#pragma thumb reset

/* 4 (id, value) pairs + enable flag (used by RaceResults_AddWinPlayer..RaceResults_AddWin). */

#pragma thumb on

void RaceResults_ClearWinPlayers(RaceResults *p) {
    u8 i;
    if (!p->winsEnabled) {
        return;
    }
    for (i = 0; i < 4; i++) {
        WinSlot *s = &p->winSlots[i];
        if (s->netPlayer != (u32)-1) {
            u8 *obj = NULL;
            if (gFrontEnd != NULL) {
                obj = (u8 *)FrontEnd_GetPlayerData(gFrontEnd, s->netPlayer, 1);
            }
            s->netPlayer = (u32)-1;
            s->wins = 0;
            if (obj != NULL) {
                *(u32 *)(obj + 0x14) = s->wins;
            }
        }
    }
}

#pragma thumb reset

/* 4 (id, value) pairs + enable flag (used by RaceResults_AddWinPlayer..RaceResults_AddWin). */

#pragma thumb on

void RaceResults_RemoveInactiveWinPlayers(RaceResults *p) {
    u8 i;
    if (!p->winsEnabled) {
        return;
    }
    for (i = 0; i < 4; i++) {
        WinSlot *s = &p->winSlots[i];
        u32 id = s->netPlayer;
        if (id != (u32)-1 && !NetSession_IsPlayerActive(NetManager_GetSession((*(void * *)data_027e018c)), id) && s->netPlayer != (u32)-1) {
            u8 *obj = NULL;
            if (gFrontEnd != NULL) {
                obj = (u8 *)FrontEnd_GetPlayerData(gFrontEnd, s->netPlayer, 1);
            }
            s->netPlayer = (u32)-1;
            s->wins = 0;
            if (obj != NULL) {
                *(u32 *)(obj + 0x14) = s->wins;
            }
        }
    }
}

void ResultEntry_SetName(u8 *p0, u8 *p1) {
    if (*(u16 *)p1 != 0) {
        s32 t0 = (s32)Text_NarrowUtf16((const u16 *)p1);
        s32 t1 = ((s32 (*)())strlen)(t0);
        s32 v2 = t1;
        if (t1 > 0xa) {
            v2 = 0xa;
        } else {
            if (v2 == 0) {
                *(u8 *)((u8 *)p0 + 0x11) = 0;
                return;
            }
        }
        memcpy(((u8 *)p0 + 0x11), (const void *)t0, v2);
        *(u8 *)((u8 *)((s32)p0 + v2) + 0x11) = 0;
        return;
    }
    OS_SPrintf(((u8 *)p0 + 0x11), data_02104fa0);
}

void ResultList_SetPoints(u8 *p0, s32 p1, s32 p2) {
    if ((u32)(s32)p1 < (u32)*(u32 *)p0) {
        *(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 5)) + 0x10) = p2;
    }
}

void ResultList_SetFinished(u8 *p0, s32 p1, s32 p2) {
    if ((u32)(s32)p1 < (u32)*(u32 *)p0) {
        *(u8 *)((u8 *)((s32)p0 + ((s32)p1 << 5)) + 0x14) = p2;
    }
}

s32 ResultList_GetCount(u8 *p0) {
    return *(u32 *)p0;
}

s32 ResultList_GetCharacter(u8 *p0, s32 p1) {
    if ((u32)(s32)p1 < (u32)*(u32 *)p0) {
        return *(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 5)) + 0x4);
    }
    return 0;
}

s32 ResultList_GetRank(u8 *p0, s32 p1) {
    if ((u32)(s32)p1 < (u32)*(u32 *)p0) {
        return *(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 5)) + 0xc);
    }
    return 0;
}

s32 ResultList_GetTime(u8 *p0, s32 p1) {
    if ((u32)(s32)p1 < (u32)*(u32 *)p0) {
        return *(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 5)) + 0x8);
    }
    return 0;
}

s32 ResultList_GetPoints(u8 *p0, s32 p1) {
    if ((u32)(s32)p1 < (u32)*(u32 *)p0) {
        return *(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 5)) + 0x10);
    }
    return 0;
}

s32 ResultList_IsFinished(u8 *p0, s32 p1) {
    if ((u32)(s32)p1 < (u32)*(u32 *)p0) {
        return *(u8 *)((u8 *)((s32)p0 + ((s32)p1 << 5)) + 0x14);
    }
    return 0;
}

s32 ResultList_GetName(u8 *p0, s32 p1) {
    if ((u32)(s32)p1 < (u32)*(u32 *)p0) {
        return (((s32)((u8 *)p0 + 0x4) + ((s32)p1 << 5)) + 0x11);
    }
    return 0;
}

s32 ResultList_GetNetPlayer(u8 *p0, s32 p1) {
    if ((u32)(s32)p1 < (u32)*(u32 *)p0) {
        return *(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 5)) + 0x20);
    }
    return 0;
}

#pragma thumb reset

/* 4 (id, value) pairs + enable flag (used by RaceResults_AddWinPlayer..RaceResults_AddWin). */

#pragma thumb on

u32 ResultList_GetWins(u8 *p, s32 idx) {
    u32 id = *(u32 *)(p + idx * 32 + 0x20);
    u8 i;
    RaceResults *s = gRaceResults;
    for (i = 0; i < 4; i++) {
        if (id == s->winSlots[i].netPlayer) {
            return s->winSlots[i].wins;
        }
    }
    return 0;
}

static inline BOOL IsLE_0201fb08(const UnkEntry_0201fb08 *a, const UnkEntry_0201fb08 *b) {
    BOOL r = FALSE;
    if (a->key <= b->key) {
        r = TRUE;
    }
    return r;
}

void ResultList_RankByShortestTime(UnkList_0201fb08 *p) {
    u32 k, i, j;
    for (i = 0; i < p->count; i++) {
        p->e[i].rank = p->count;
    }
    for (k = 0; k < p->count; k++) {
        for (j = 0; j < p->count; j++) {
            if (IsLE_0201fb08(&p->e[k], &p->e[j])) {
                p->e[k].rank = p->e[k].rank - 1;
            }
        }
    }
}

void ResultList_RankByLongestTime(UnkList_0201fb68 *p) {
    u32 k, i, j;
    for (i = 0; i < p->count; i++) {
        p->e[i].rank = p->count;
    }
    for (k = 0; k < p->count; k++) {
        for (j = 0; j < p->count; j++) {
            if (p->e[k].key >= p->e[j].key) {
                p->e[k].rank = p->e[k].rank - 1;
            }
        }
    }
}

void ResultList_RankByPoints(UnkStruct_0201fbb8 *p) {
    u32 k, i, j;
    for (i = 0; i < p->count; i++) {
        p->tab[i].rank = p->count;
    }
    for (k = 0; k < p->count; k++) {
        for (j = 0; j < p->count; j++) {
            if (p->tab[k].key2 >= p->tab[j].key2) {
                p->tab[k].rank = p->tab[k].rank - 1;
            }
        }
    }
}

#pragma thumb reset

/* 4 (id, value) pairs + enable flag (used by RaceResults_AddWinPlayer..RaceResults_AddWin). */

#pragma thumb on

s32 RaceResults_ctor(UnkStruct_0201fc08_RaceResults_ctor *p) {
    UnkSlot_0201f754 *s;
    UnkGroup_0201fc08 *g;
    UnkEntry_0201fc08 *e;
    u8 *b;
    s = p->slots.slot;
    do {
        s->id = (u32)-1;
        s->val = 0;
        s++;
    } while (s < p->slots.slot + 4);
    p->slots.enabled = 0;
    g = p->g;
    do {
        g->f0 = 0;
        e = g->e;
        g++;
        do {
            e->f0 = 0;
            e->f4 = 0;
            e->f8 = 0;
            e->fc = 0;
            e->f10 = 0;
            e->f1c = -1;
            b = e->f11;
            b[0] = 0;
            b[1] = 0;
            b[2] = 0;
            b[3] = 0;
            b[4] = 0;
            b[5] = 0;
            b[6] = 0;
            b[7] = 0;
            b[8] = 0;
            b[9] = 0;
            b[10] = 0;
            e++;
        } while (e < (UnkEntry_0201fc08 *)g);
    } while (g < p->g + 4);
    p->f334 = 0;
    p->f33c = 0;
    p->f340 = 0;
    p->f348 = 0;
    p->f34c = 0;
    p->f34d = 0;
    p->f34e = 0;
    return (s32)p;
}

#pragma thumb reset

