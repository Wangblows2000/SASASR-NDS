#include <nitro/types.h>
#include "base.h"

typedef struct ResultEntry ResultEntry;
typedef struct ResultList ResultList;

struct ResultEntry {
    /* 000 */ s32 character;  /* Racer+83c */
    /* 004 */ u32 time;  /* Racer+aa8 */
    /* 008 */ u32 rank;  /* zero based */
    /* 00c */ u32 points;  /* race points, or the sum in the standings */
    /* 010 */ u8 isFinished;  /* second argument of Racer_FinishRace; 0 = the result does not count as finished */
    /* 011 */ char name [11];  /* at most 10 characters and 0 */
    /* 01c */ s32 netPlayer;  /* +1c -1 = none */
};

struct ResultList {
    /* 000 */ u32 count;  /* at most 6 */
    /* 004 */ ResultEntry entries[6];
};

extern u8 *gRaceResults;
extern u8 *gGameData;
extern void *data_027e018c;
extern u8 *volatile gRacers[];
extern char data_02104fa0[];

void *NetManager_GetSession(void *);
u32 NetSession_GetLocalPlayer(void *);
BOOL NetSession_IsPlayerActive(void *, u32);
s32 NetSession_GetPlayerName(void *, u32);
void ResultEntry_SetName(ResultEntry *e, s32 t, BOOL flag);
s32 strlen(const char *s);
void memcpy(void *dst, const void *src, u32 n);

#pragma thumb on
#pragma opt_strength_reduction off

static inline BOOL IsOnline_0201fc98(u8 *g)
{
    switch (*(s32 *)(g + 0xb08)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 16:
        return FALSE;
    case 12:
    case 13:
    case 14:
    case 15:
        return TRUE;
    }
    return FALSE;
}

static inline BOOL IsState15_0201fc98(u8 *g)
{
    switch (*(s32 *)(g + 0xb08)) {
    case 15:
        return TRUE;
    default:
        return FALSE;
    }
}

static inline void SetId_0201fc98(ResultList *s, u32 k, u32 id)
{
    if (k < s->count) {
        s->entries[k].netPlayer = id;
    }
}

static inline void SetF0_0201fc98(ResultList *s, u32 k, s32 v)
{
    if (k < s->count) {
        s->entries[k].character = v;
    }
}

static inline void SetInfo_0201fc98(ResultList *s, u32 k, s32 t, BOOL flag)
{
    if (k < s->count) {
        ResultEntry_SetName(&s->entries[k], t, flag);
    }
}

static inline void SetName_0201fc98(ResultList *s, u32 k, const char *str)
{
    s32 len;
    if (k < s->count) {
        len = strlen(str);
        str = data_02104fa0;
        if (len > 10) {
            len = 10;
        } else if (len == 0) {
            s->entries[k].name[0] = 0;
            return;
        }
        {
            ResultEntry *e = &s->entries[k];
            memcpy(e->name, str, len);
        }
        s->entries[k].name[len] = 0;
    }
}

void RaceResults_SetupRacers(void *unused, u32 n)
{
    ResultList *s;
    u32 sel;
    BOOL flag;
    u32 id;
    u32 i;
    u32 k;
    u8 *g;

    s = (ResultList *)(gRaceResults + 0x24);
    if (n <= 6) {
        s->count = n;
    } else {
        s->count = 6;
    }
    sel = 0;
    g = gGameData;
    if (IsOnline_0201fc98(g)) {
        flag = IsState15_0201fc98(g);
        id = NetSession_GetLocalPlayer(NetManager_GetSession(data_027e018c));
        for (i = 0; i < n; i++) {
            if (id == *(u32 *)(gRacers[i] + 0xba0)) {
                sel = i;
                SetId_0201fc98(s, 0, id);
                SetF0_0201fc98(s, 0, *(s32 *)(gRacers[i] + 0x83c));
                if (NetSession_IsPlayerActive(NetManager_GetSession(data_027e018c), id)) {
                    SetInfo_0201fc98(s, 0, NetSession_GetPlayerName(NetManager_GetSession(data_027e018c), id), FALSE);
                } else {
                    SetName_0201fc98(s, 0, data_02104fa0);
                }
                break;
            }
        }
        k = 1;
        for (i = 0; i < n; i++) {
            if (i == sel) {
                continue;
            }
            id = *(u32 *)(gRacers[i] + 0xba0);
            SetId_0201fc98(s, k, id);
            SetF0_0201fc98(s, k, *(s32 *)(gRacers[i] + 0x83c));
            if (NetSession_IsPlayerActive(NetManager_GetSession(data_027e018c), id)) {
                SetInfo_0201fc98(s, k, NetSession_GetPlayerName(NetManager_GetSession(data_027e018c), id), flag);
            } else {
                SetName_0201fc98(s, k, data_02104fa0);
            }
            k++;
        }
    } else {
        SetId_0201fc98(s, 0, 0);
        for (i = 0; i < n; i++) {
            SetF0_0201fc98(s, i, *(s32 *)(gRacers[i] + 0x83c));
        }
    }
}
#pragma thumb reset
