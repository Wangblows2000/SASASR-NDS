/* Local two-player session.
 *
 * Takes the place of the game's link layer (wireless host/guest, Wi-Fi, download play). The game
 * keeps its own session object, lobby records and race rules; this file supplies a link that has
 * both players on this console and no transport. With no local game open every function answers
 * as the original did with networking switched off. */
#include "local_session.h"
#include "local_hud.h"

#include "engine/Audio/STAudio.h"
#include "engine/Core/Lookup2Hash.h"
#include "engine/Graphics/Display.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Graphics/ScreenFade.h"
#include "engine/Graphics/Ui/UiSceneManager.h"
#include "engine/Input/Pad.h"
#include "engine/Memory/Heap.h"
#include "engine/Script/ScriptVm.h"
#include "game/Camera/Camera.h"
#include "game/HUD/Hud.h"
#include "game/Menu/FrontEnd.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Menu/ScriptParams.h"
#include "game/Menu/ScriptRace.h"
#include "game/Network/NetEventQueue.h"
#include "game/Network/NetHeap.h"
#include "game/Network/NetInfoRequests.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetSession.h"
#include "game/Network/RequestLimiter.h"
#include "game/Network/WirelessHostLink.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"
#include "game/Results/RaceResults.h"
#include "game/Results/ResultsPanel.h"
#include "game/Save/GameData.h"

enum {
    LINK_HOST = 1,
    LINK_STATE_RUNNING = 5,
    NET_HEAP_SIZE = 0x8000,     /* session, link object and queued events; 0x4c000 with a radio */
    LINK_TAG = 0x43,
    FULL_SIGNAL = 3
};

/* Synchronisation points of the lobby scripts (ScriptNet_SetSyncState). */
enum {
    SYNC_LOBBY = 0x03,
    SYNC_CHARACTER = 0x05,
    SYNC_CHARACTERS_LOCKED = 0x06
};

enum { KEY_A = 0x001, KEY_B = 0x002, KEY_START = 0x008 };
enum { GRID_COLUMNS = 5, GRID_ROWS = 4 };
enum { TYPE_HUMAN = 0, TYPE_AI = 1, TYPE_NETWORK = 2 };
enum { MODE_RACE = 12, MODE_ELIMINATOR = 13 };
enum { MAX_LOCAL_RACERS = 4 };  /* the arrays of the network modes have four entries */

typedef struct Track Track;

#define FIELD(p, off, type) (*(type *)((u8 *)(p) + (off)))
#define RACER(i) ((Racer *)gRacers[i])

/* The game's base types and the KallistiOS headers exclude each other, so the few platform
 * functions used here are declared directly. */
u16 input_ds_keys(int player);
void gfx3d_set_viewport(float x, float y, float w, float h);
void *memset(void *dst, int value, unsigned int size);
void *memcpy(void *dst, const void *src, unsigned int size);
unsigned int strlen(const char *text);
_Bool input_connected(int player);      /* input.c: its controller is plugged in, in whatever port */

void *_Znwm(unsigned long size);
void _ZdlPv(void *p);
extern u8 data_027e018c[];      /* NetManager * */
extern FrontEnd *gFrontEnd;
extern ScreenFade *gScreenFade;
extern RenderList *gRenderList;
extern Track *gTrack;
extern Race *gRace;
extern GameData *gGameData;
extern UiSceneManager gUiSceneManager;

static struct {
    u8 stopRequested;
    u8 entryOpen;
    u8 lastSync;
    u8 frame;
    u8 cursor;          /* cell of player 2 in the character grid */
    s8 shownCell;       /* cell that carries the mark of player 2, -1 = none */
    s8 current;         /* player whose racer code runs, -1 = none */
    u8 padReady;
    u8 duel;            /* no computer racers */
    Pad pad;            /* controller 2 */
} sLocal = { .shownCell = -1, .current = -1 };

static struct {
    CameraManager *first, *second;
    Pad *firstPad;
    ScreenFade fades[LOCAL_PLAYERS];
    s32 section[LOCAL_PLAYERS];
    Racer *racers[LOCAL_PLAYERS];
    LocalHudState hud[LOCAL_PLAYERS];
    u8 placeShown[LOCAL_PLAYERS];
    s32 finishWait;         /* frames until the results open */
    u16 stamp;
} sSplit;

u8 gLocalView;
u8 gLocalFirstLayer;
u8 gLocalLastLayer = 3;

static NetManager *manager(void)
{
    return *(NetManager **)data_027e018c;
}

/* ===========================================================================================
 * Link
 * =========================================================================================== */

NetManager *NetManager_ctor(NetManager *o)
{
    NetHeap *heap;

    memset(o, 0, sizeof(*o));
    *(NetManager **)data_027e018c = o;
    Heap_Push(0);
    heap = _Znwm(8);
    NetHeap_ctor((u8 *)heap, NET_HEAP_SIZE);
    o->heap = heap;
    NetEventQueue_SetHeap((u8 *)&o->events, (s32)heap);
    o->session = NetSession_ctor(_Znwm(sizeof(NetSession)), heap, (u32)&o->events);
    o->requestLimiter = RequestLimiter_ctor(_Znwm(sizeof(RequestLimiter)));
    Heap_Pop();
    return o;
}

static BOOL second_pad_present(void) { return input_connected(1); }

/* The ASCII names of players without a licence name. */
static void default_name(u16 *name, int player)
{
    static const char text[] = "PLAYER ";
    int i;
    for (i = 0; text[i] != 0; i++)
        name[i] = text[i];
    name[i++] = '1' + player;
    name[i] = 0;
}

static LobbyPlayer *lobby_player(int i)
{
    return gFrontEnd != NULL ? (LobbyPlayer *)FrontEnd_GetPlayerData(gFrontEnd, i, 1) : NULL;
}

static void add_second_player(NetManager *o)
{
    NetSession *s = o->session;
    NetSession_AddPlayer((u8 *)s, 1);
    default_name(s->names[1], 1);
    /* The original asks the other console for the name. */
    NetInfoRequests_Remove((u32 *)s->requests, 1, NET_INFO_NAME);
    s->states[1] = s->localState;
}

BOOL NetManager_StartHostLink(UnkMgr_w11 *mgr, u8 minRate, u8 maxRate)
{
    NetManager *o = (NetManager *)mgr;
    WirelessHostLink *link;

    (void)minRate, (void)maxRate;
    NetManager_ClearEvents((UnkStruct_02043124 *)o);
    if (o->link != NULL)
        return FALSE;
    link = (WirelessHostLink *)NetHeap_Alloc((u8 *)o->heap, sizeof(*link), LINK_TAG);
    if (link == NULL)
        return FALSE;
    memset(link, 0, sizeof(*link));
    link->gameInfo = (NetGameInfo *)NetHeap_Alloc((u8 *)o->heap, sizeof(NetGameInfo), LINK_TAG);
    memset(link->gameInfo, 0, sizeof(NetGameInfo));
    link->base.session = o->session;
    link->base.heap = o->heap;
    link->base.eventQueue = &o->events;
    link->base.type = LINK_HOST;
    link->base.state = LINK_STATE_RUNNING;
    link->isParentStarted = 1;
    link->isEntryOpen = 1;
    o->linkMemory = link;
    o->hostLink = link;
    o->link = &link->base;

    memset(&sLocal, 0, sizeof(sLocal));
    sLocal.shownCell = -1;
    sLocal.current = -1;
    sLocal.entryOpen = 1;
    if (o->session->localName[0] == 0)
        default_name(o->session->localName, 0);
    NetSession_Join((UnkStruct_netgrp *)o->session, 0);
    if (second_pad_present())
        add_second_player(o);
    return TRUE;
}

/* The links of the original that need a second console or a server never open. */
BOOL NetManager_StartClientLink(UnkMgr_w11 *o) { (void)o; return FALSE; }
BOOL NetManager_StartWfcLink(UnkMgr_w11 *o, u32 arg) { (void)o, (void)arg; return FALSE; }
BOOL NetManager_StartMultibootHost(UnkMgr_w11 *o) { (void)o; return FALSE; }
BOOL NetManager_CreateWfsShare(UnkMgr_w11 *o) { (void)o; return FALSE; }
s32 NetManager_GetWfcLink(u8 *o) { (void)o; return 0; }
s32 NetManager_GetClientLink(u8 *o) { (void)o; return 0; }
s32 NetManager_GetMultibootParent(u8 *o) { (void)o; return 0; }
s32 NetManager_GetWfsShare(u8 *o) { (void)o; return 0; }
s32 NetManager_InitDwc(s32 o) { (void)o; return 0; }
u8 NetManager_EnsureDwcInit(NetManager *o) { (void)o; return 0; }
void NetManager_ClearDwcInitResult(s32 o) { FIELD(o, 0x2c, u8) = 0; }
void NetManager_RunWfcUtility(void **o) { (void)o; }
void NetManager_unk_02043120(void) {}

s32 NetManager_GetHostLink(u8 *o) { return (s32)((NetManager *)o)->hostLink; }
s32 NetManager_GetSession(u8 *o) { return (s32)((NetManager *)o)->session; }

s32 NetManager_GetLinkType(u8 *o)
{
    NetLink *link = ((NetManager *)o)->link;
    return link != NULL ? link->type : 0;
}

s32 NetManager_GetLinkState(u8 *o)
{
    NetLink *link = ((NetManager *)o)->link;
    return link != NULL ? link->state : 0;
}

s32 NetManager_GetLinkLevel(u8 *o)
{
    return ((NetManager *)o)->link != NULL ? FULL_SIGNAL : 0;
}

s32 NetManager_Stop(u8 *p)
{
    NetManager *o = (NetManager *)p;
    NetSession_ClearTimedMessage((s32)o->session);
    if (o->link != NULL)
        sLocal.stopRequested = 1;
    return 1;
}

void NetManager_DispatchEvents(u8 *p, void *context, UnkCb_020430ec callback)
{
    NetManager *o = (NetManager *)p;
    NetEvent *event;
    while ((event = (NetEvent *)NetEventQueue_Peek((u8 *)&o->events)) != NULL) {
        if (callback != NULL)
            callback(context, event);
        NetEventQueue_Remove((u8 *)&o->events, (u8 *)event);
    }
}

void NetManager_ClearEvents(UnkStruct_02043124 *o)
{
    NetManager_DispatchEvents((u8 *)o, NULL, NULL);
}

BOOL NetManager_IsStopped(UnkMgr_w11 *mgr, BOOL force)
{
    if (NetManager_GetLinkType((u8 *)mgr) != 0) {
        if (force)
            NetManager_Update(mgr);
        return FALSE;
    }
    NetManager_ClearEvents((UnkStruct_02043124 *)mgr);
    return TRUE;
}

/* Race messages (start time, results, name requests) are for other consoles. Both racers live
 * here and the game has already applied their content. */
void NetManager_SendData(UnkStruct_020431e4_NetManager_SendData *o, s32 data, s32 size, s32 retries)
{
    (void)o, (void)data, (void)size, (void)retries;
}

void NetManager_SendPacket(UnkStruct_020431f4_NetManager_SendPacket *o, s32 packet, s32 reliable, s32 retries)
{
    (void)o, (void)packet, (void)reliable, (void)retries;
}

/* ===========================================================================================
 * Lobby records of player 2
 * =========================================================================================== */

static BOOL pressed(s32 counter) { return counter == 1; }
static BOOL repeated(s32 counter) { return counter == 1 || (counter > 20 && counter % 6 == 0); }

/* Cells of the character screen in row order: racer keys of the parameter file, as in the script. */
static const s32 kGridRacer[GRID_COLUMNS * GRID_ROWS] = {
    53101445, 1413828183, 909366932, -1520838191, -1883632654, 1019656461, 1813534482, 915799591,
    -132856920, 1148217397, -534267612, 635623066, -404389548, -414449508, 896835133, -971705636,
    2006382485, -1010174560, 1209612346, -485111262
};

/* The number of the racer comes from the parameter file, the way the script asks for it. */
static BOOL cell_owned(int cell)
{
    struct { u8 head[0xc]; const u32 *args; s32 count; u32 value, type; u8 spare[8]; } call;
    const u32 args[3] = { (u32)kGridRacer[cell], 0x17fd3550, 0xfbe46712 };

    memset(&call, 0, sizeof(call));
    call.args = args;
    call.count = 3;
    ScriptParams_GetRacerParam(NULL, (void *)&call);
    return SaveData_IsRacerOwned((u8 *)gGameData + 0x174, call.value);
}

static u32 object_key(const char *prefix, int cell)
{
    char name[40];
    u32 n = strlen(prefix);
    memcpy(name, prefix, n);
    name[n] = '0' + (cell + 1) / 10;
    name[n + 1] = '0' + (cell + 1) % 10;
    return Hash_Lookup2((const u8 *)name, n + 2, 0x04c11db7);
}

/* The script marks the character of another player only once it is locked. Player 2 needs to see
 * the choice before that, so the same mark is shown here, blinking until it is locked. */
static void show_mark(int cell, BOOL marked)
{
    static const u32 kMarked = 0xd3081b30, kOwned = 0xa8e3df34, kLockedOut = 0x53e206f2;
    static const u32 kPlayer2Icon = 0x81b59b53;
    void *scenes = (void *)&gUiSceneManager;
    u32 frame = marked ? kMarked : cell_owned(cell) ? kOwned : kLockedOut;

    if (marked) {
        u32 icon = object_key("CHARSEL_BOT\\PLYRICON_BTN", cell);
        /* Both, like the SetTexture of the scripts: the picture is loaded only when an object needs it. */
        UiSceneManager_SwapTexture((s32)scenes, icon, kPlayer2Icon, FALSE);
        UiSceneManager_SetTexture((s32)scenes, icon, kPlayer2Icon);
    }
    UiSceneManager_SetAnimProgress(scenes, object_key("CHARSEL_BOT\\BTNSTATE_BTN", cell), frame, frame, 0);
}

static void choose_character(LobbyPlayer *one, LobbyPlayer *two)
{
    const Pad *pad = &sLocal.pad;
    int column = sLocal.cursor % GRID_COLUMNS;
    int row = sLocal.cursor / GRID_COLUMNS;
    BOOL blink;

    if (!two->isCharacterLocked) {
        if (repeated(pad->left) && column > 0)
            column--;
        else if (repeated(pad->right) && column < GRID_COLUMNS - 1)
            column++;
        else if (repeated(pad->up) && row > 0)
            row--;
        else if (repeated(pad->down) && row < GRID_ROWS - 1)
            row++;
        sLocal.cursor = row * GRID_COLUMNS + column;
        if (pressed(pad->a) && cell_owned(sLocal.cursor) &&
            !(one->isCharacterLocked && one->character == sLocal.cursor)) {
            two->isCharacterLocked = 1;
            two->character = sLocal.cursor;
        }
    } else if (pressed(pad->b)) {
        two->isCharacterLocked = 0;
        two->character = 0xff;
    }

    blink = two->isCharacterLocked || (sLocal.frame & 16) == 0;
    if (sLocal.shownCell >= 0 && (sLocal.shownCell != sLocal.cursor || !blink)) {
        show_mark(sLocal.shownCell, FALSE);
        sLocal.shownCell = -1;
    }
    if (blink && sLocal.shownCell < 0) {
        show_mark(sLocal.cursor, TRUE);
        sLocal.shownCell = sLocal.cursor;
    }
}

/* Player 2 follows every step of player 1 and adds the own choices: ready and character. */
static void update_lobby(NetManager *o)
{
    LobbyPlayer *one = lobby_player(0);
    LobbyPlayer *two = lobby_player(1);
    u8 sync;

    if (one == NULL || two == NULL || !NetSession_IsPlayerActive((s32)o->session, 1))
        return;
    sync = one->syncState[0] & 0x7f;
    if (sync != sLocal.lastSync) {
        if (sync == SYNC_LOBBY) {
            two->isReady = 0;
            two->isCharacterLocked = 0;
        } else if (sync == SYNC_CHARACTER && sLocal.lastSync != SYNC_CHARACTERS_LOCKED) {
            two->isCharacterLocked = 0;
            two->character = 0xff;
            sLocal.cursor = 1;
            sLocal.shownCell = -1;
        }
        sLocal.lastSync = sync;
    }

    two->syncState[1] = sync;
    two->syncState[0] = one->syncState[0];
    two->syncAcks = 3;
    two->randomSeed = one->randomSeed;
    two->trackVote = one->trackVote;
    two->mode = one->mode;
    two->hasVoted = one->hasVoted;
    two->leader = one->leader;
    memcpy(two->unk_b, one->unk_b, sizeof(two->unk_b));
    memcpy(two->ownedTracks, one->ownedTracks, sizeof(two->ownedTracks));

    if (sync == SYNC_LOBBY && sLocal.entryOpen) {
        if (pressed(sLocal.pad.a))
            two->isReady = !two->isReady;
    } else if (sync == SYNC_CHARACTER && (one->syncState[0] & 0x80)) {
        choose_character(one, two);
    }
}

/* Called once per frame, right after the vertical blank. */
void NetManager_Update(UnkMgr_w11 *mgr)
{
    NetManager *o = (NetManager *)mgr;
    NetSession *s = o->session;

    if (o->link == NULL)
        return;
    sLocal.frame++;
    NetSession_Update((u8 *)s);
    s->states[1] = s->localState;

    if (gRace == NULL && sLocal.entryOpen) {
        BOOL active = NetSession_IsPlayerActive((s32)s, 1);
        if (!active && second_pad_present())
            add_second_player(o);
        else if (active && !second_pad_present())
            NetSession_RemovePlayer((u8 *)s, 1);
    }
    update_lobby(o);

    if (sLocal.stopRequested) {
        sLocal.stopRequested = 0;
        NetHeap_Free((u8 *)o->heap, (s32)o->hostLink->gameInfo);
        NetHeap_Free((u8 *)o->heap, (s32)o->linkMemory);
        o->linkMemory = NULL;
        o->hostLink = NULL;
        o->link = NULL;
        NetSession_Reset((u8 *)s);
    }
}

/* ===========================================================================================
 * Functions of the removed links that the game still calls
 * =========================================================================================== */

s32 NetLink_GetState(u8 *link) { return ((NetLink *)link)->state; }
s32 NetLink_GetType(s32 link) { return ((NetLink *)link)->type; }
void NetLink_SetFreeRunning(s32 link, s32 on) { (void)link, (void)on; }

s32 WirelessHostLink_GetGameInfo(s32 link) { return (s32)((WirelessHostLink *)link)->gameInfo; }
s32 WirelessHostLink_GetWmError(s32 link) { (void)link; return 0; }
s32 WirelessHostLink_IsEntryClosed(s32 link) { (void)link; return !sLocal.entryOpen; }
void WirelessHostLink_RequestUpdateGameInfo(s32 link) { (void)link; }
void WirelessHostLink_RequestSetMpFrequency(s32 link, s32 frequency) { (void)link, (void)frequency; }

void WirelessHostLink_RequestCloseEntry(s32 link)
{
    ((WirelessHostLink *)link)->isEntryOpen = 0;
    sLocal.entryOpen = 0;
}

void WirelessHostLink_RequestOpenEntry(s32 link)
{
    ((WirelessHostLink *)link)->isEntryOpen = 1;
    sLocal.entryOpen = 1;
}

BOOL WirelessClientLink_GetFirstHost(WirelessClientLink *o, u32 *i, void *info, u32 *id, u8 *level, u8 *closed)
{
    (void)o, (void)i, (void)info, (void)id, (void)level, (void)closed;
    return FALSE;
}

BOOL WirelessClientLink_GetNextHost(WirelessClientLink *o, u32 *i, void *info, u32 *id, u8 *level, u8 *closed)
{
    (void)o, (void)i, (void)info, (void)id, (void)level, (void)closed;
    return FALSE;
}

s32 WirelessClientLink_GetWmError(s32 link) { (void)link; return 0; }
void WirelessClientLink_RequestConnect(s32 link, s32 id) { (void)link, (void)id; }
void WirelessClientLink_RequestDisconnect(s32 link) { (void)link; }
void WirelessClientLink_StopWireless(WirelessClientLink *o, s32 wait) { (void)o, (void)wait; }

s32 WfsShare_GetBusyBitmap(void) { return 0; }
s32 WfsShare_GetCurrentBitmap(void) { return 0; }
s32 WfsShare_HasReceivedPacket(void) { return 0; }
void WfsShare_Begin(u8 *o, s32 arg) { (void)o, (void)arg; }

/* Second name for a function; as assembler because the prototypes in the headers differ. */
#define ALIAS(name, target) __asm__(".global _" #name "\n\t.set _" #name ", _" #target)

/* Reached only with a Wi-Fi link, which never exists, or from the tables of the link classes. */
s32 LocalSession_NoLink(void);
s32 LocalSession_NoLink(void) { return 0; }
#define NO_LINK(name) ALIAS(name, LocalSession_NoLink)
NO_LINK(WfcLink_CanChangeFriendList);
NO_LINK(WfcLink_ConsumeFriendsChanged);
NO_LINK(WfcLink_ConsumeUserDataDirty);
NO_LINK(WfcLink_GetFriendPlayerCount);
NO_LINK(WfcLink_GetFriendStatus);
NO_LINK(WfcLink_IsMatchSuspended);
NO_LINK(WfcLink_IsRankingReady);
NO_LINK(WfcLink_RequestAnybodyMatch);
NO_LINK(WfcLink_RequestFriendMatch);
NO_LINK(WfcLink_RequestHostGame);
NO_LINK(WfcLink_RequestJoinFriend);
NO_LINK(WfcLink_RequestLeaveMatch);
NO_LINK(WfcLink_RequestRankingInit);
NO_LINK(WfcLink_RequestRankingShutdown);
NO_LINK(WfcLink_RequestResumeMatch);
NO_LINK(WfcLink_RequestSuspendMatch);
NO_LINK(WfcLink_RequestUpdateServers);
NO_LINK(WfcLink_UpdateOwnStatus);
NO_LINK(FriendKeyExchange_OnFriendData);
NO_LINK(FriendKeyExchange_OnMessage);
NO_LINK(NetLink_dtor);
NO_LINK(NetLink_deletingDtor);
#define LINK_CLASS(name)            \
    NO_LINK(name##_dtor);           \
    NO_LINK(name##_deletingDtor);   \
    NO_LINK(name##_GetLinkLevel);   \
    NO_LINK(name##_IsFinished);     \
    NO_LINK(name##_Shutdown);       \
    NO_LINK(name##_SendData);       \
    NO_LINK(name##_SendPacket);     \
    NO_LINK(name##_Transmit);       \
    NO_LINK(name##_ForceError);     \
    NO_LINK(name##_HandleMessage);  \
    NO_LINK(name##_Update)
LINK_CLASS(WfcLink);
LINK_CLASS(WirelessClientLink);
LINK_CLASS(WirelessHostLink);

/* ===========================================================================================
 * Script functions of download play, friends and leaderboards: no server, no entries
 * =========================================================================================== */

void LocalScript_Nothing(void *self, u8 *call);
void LocalScript_Zero(void *self, u8 *call);
void LocalScript_One(void *self, u8 *call);
void LocalScript_MinusOne(void *self, u8 *call);
void LocalScript_Nil(void *self, u8 *call);

/* The result of a script call is at +14 of the call record. */
void LocalScript_Nothing(void *self, u8 *call) { (void)self, (void)call; }
void LocalScript_Zero(void *self, u8 *call) { (void)self; ScriptVariant_SetInt(call + 0x14, 0); }
void LocalScript_One(void *self, u8 *call) { (void)self; ScriptVariant_SetInt(call + 0x14, 1); }
void LocalScript_MinusOne(void *self, u8 *call) { (void)self; ScriptVariant_SetInt(call + 0x14, -1); }
void LocalScript_Nil(void *self, u8 *call) { (void)self; ScriptVariant_Assign(call + 0x14, (u8 *)&kScriptNil); }

ALIAS(ScriptNet_CreateLeaderboards, LocalScript_Nothing);
ALIAS(ScriptNet_DestroyLeaderboards, LocalScript_Nothing);
ALIAS(ScriptNet_NextLeaderboardPage, LocalScript_Nothing);
ALIAS(ScriptNet_PrevLeaderboardPage, LocalScript_Nothing);
ALIAS(ScriptNet_UpdateFriendServer, LocalScript_Nothing);
ALIAS(ScriptNet_unk_02051a04, LocalScript_Nothing);
ALIAS(ScriptNet_StopSingleCardHost, LocalScript_Nothing);
ALIAS(ScriptNet_StoreSingleCardGuestName, LocalScript_Nothing);
ALIAS(ScriptNet_KickSingleCardGuest, LocalScript_Nothing);
ALIAS(ScriptNet_StartSingleCardRace, LocalScript_Nothing);
ALIAS(ScriptNet_CancelSingleCardStart, LocalScript_Nothing);
ALIAS(ScriptNet_UpdateLeaderboards, LocalScript_One);
ALIAS(ScriptNet_UploadTimeTrialScores, LocalScript_One);
ALIAS(ScriptNet_GetPendingUploadCount, LocalScript_Zero);
ALIAS(ScriptNet_GetPendingUploadTrack, LocalScript_MinusOne);
ALIAS(ScriptNet_GetLeaderboardTrack, LocalScript_Zero);
ALIAS(ScriptNet_GetLeaderboardEntryRank, LocalScript_Zero);
ALIAS(ScriptNet_NextLeaderboardType, LocalScript_Zero);
ALIAS(ScriptNet_GetLeaderboardType, LocalScript_Zero);
ALIAS(ScriptNet_GetNextLeaderboardType, LocalScript_Zero);
ALIAS(ScriptNet_GetLeaderboardEntryCount, LocalScript_Zero);
ALIAS(ScriptNet_AreAllLeaderboardsEmpty, LocalScript_One);
ALIAS(ScriptNet_GetLeaderboardPageCount, LocalScript_Zero);
ALIAS(ScriptNet_GetLeaderboardOwnRow, LocalScript_MinusOne);
ALIAS(ScriptNet_GetLeaderboardError, LocalScript_Zero);
ALIAS(ScriptNet_GetFriendsByStatus, LocalScript_Zero);
ALIAS(ScriptNet_UpdateSingleCardHost, LocalScript_One);
ALIAS(ScriptNet_HasSingleCardGuest, LocalScript_Zero);
ALIAS(ScriptNet_UpdateSingleCardStart, LocalScript_Zero);
ALIAS(ScriptNet_GetLeaderboardEntryName, LocalScript_Nil);
ALIAS(ScriptNet_GetLeaderboardEntryCharacter, LocalScript_Nil);
ALIAS(ScriptNet_GetLeaderboardEntryTime, LocalScript_Nil);
ALIAS(ScriptNet_GetLeaderboardEntryLastUpdate, LocalScript_Nil);
ALIAS(ScriptNet_GetSingleCardPlayerName, LocalScript_Nil);
ALIAS(ScriptNet_StartSingleCardHost, LocalScript_Nothing);

/* ===========================================================================================
 * Menu entry and race setup
 * =========================================================================================== */

BOOL LocalSession_IsActive(void)
{
    return manager() != NULL && manager()->link != NULL;
}

void *LocalSession_GetWinner(void)
{
    int i;
    for (i = 0; LocalSession_IsRace() && i < LOCAL_PLAYERS; i++)
        if (sSplit.racers[i] != NULL && sSplit.racers[i]->racePosition == 1) return sSplit.racers[i];
    return NULL;
}

/* The result lists of the network modes show the names that the players sent. A computer racer has none
 * (RaceResults_SetupRacers writes one space): NULL for people, otherwise the name of the character in the language of the game. */
const char *LocalSession_ComputerName(u32 index)
{
    static const u32 texts[] = {        /* in the order of CharacterId, from the results of one player */
        0x61a9b14c, 0x780945c0, 0xdf66a323, 0x10f009ca, 0xf9bbfdff, 0xecbe5e87, 0x8fdf75be, 0xce265674, 0xb64569ab, 0x210a0887,
        0xc2e666ee, 0x397024d8, 0xd7e6d1a2, 0x08d2d4bb, 0xfcabf530, 0xcd5f9500, 0x8b60abb8, 0x3b899a40, 0xe039fcc6, 0x28a87eb4
    };
    const u32 scene = 0x4b516f9d;       /* the lists of the package Results */
    const ResultList *list;
    const ResultEntry *e;

    if (!LocalSession_IsActive() || gRaceResults == NULL) return NULL;
    list = (const ResultList *)RaceResults_GetCurrent((s32)gRaceResults);
    if (index >= list->count) return NULL;
    e = &list->entries[index];
    if ((e->name[0] != 0 && (e->name[0] != ' ' || e->name[1] != 0)) || (u32)e->character >= sizeof(texts) / sizeof(texts[0])) return NULL;
    return (const char *)UiSceneManager_GetString(&gUiSceneManager, scene, texts[e->character]);
}

/* Both players share one licence, so it gets the miles of the one who did better. The result list
 * has player 1 first and then the others in the order of the grid, which player 2 leads. */
int LocalSession_BestHuman(void)
{
    u8 *list;
    if (!LocalSession_IsActive() || gRaceResults == NULL)
        return 0;
    list = (u8 *)RaceResults_GetCurrent((s32)gRaceResults);
    return ResultList_GetRank(list, 1) < ResultList_GetRank(list, 0);
}

BOOL LocalSession_IsRace(void)
{
    return sSplit.racers[1] != NULL;
}

/* Script_StartScript passes every menu change through here. The wireless "join a game" list, the
 * single-card menu and the Wi-Fi menus have no meaning on one console. These entries and the Wi-Fi
 * entry of the main menu open the lobby of a new game (what "create a game" did), without computer
 * racers for the join entry, which is named a duel. The Wi-Fi menu leads to the main menu. */
u32 LocalSession_RedirectScript(u32 key)
{
    enum {
        NETWORK_JOIN = 0xa3ee885b,
        SINGLE_CARD = 0xb5b6bb40,
        NETWORK_LOBBY = 0x9be2429e,
        LOBBY_SERVER = 0x69589736,
        WFC_CONNECT = 0xcd26588d,
        NWFC_MENU = 0x55468db7,
        MAIN_MENU = 0x5e20e9d3
    };
    u8 call[0x20];
    s32 zero = 0;
    void *args = &zero;

    switch (key) {
    case WFC_CONNECT:
    case NETWORK_JOIN:
    case SINGLE_CARD:
        if (LocalSession_IsActive())
            return LOBBY_SERVER;
        memset(call, 0, sizeof(call));
        ScriptNet_ResetSession();
        ScriptNet_ResetPlayers();
        /* the network menu, which is left out, began the results of the session */
        RaceResults_Reset((UnkStruct_02020020 *)gRaceResults);
        gRaceResults->raceCount = 1;
        /* Four challenges asked for Wi-Fi games (play with a friend, win, lap a player, 40 hits). They
         * now ask for split screen, so these marks stand for that. */
        gRaceResults->isWfcMode = gRaceResults->isWfcFriendMode = 1;
        ScriptNet_StartWirelessHost(NULL, call);
        sLocal.duel = key == NETWORK_JOIN;
        return LocalSession_IsActive() ? LOBBY_SERVER : MAIN_MENU;
    case NETWORK_LOBBY:
        return LOBBY_SERVER;
    case NWFC_MENU:
        memset(call, 0, sizeof(call));
        memcpy(call + 0xc, &args, sizeof(args));
        ScriptRace_SetWfcMode(0, call);
        return MAIN_MENU;
    default:
        return key;
    }
}

/* SetupInGameData adds player 1 as local and player 2 as network racer. Player 2 becomes a second
 * local racer; computer racers fill the grid of the modes that have a route to drive. */
void LocalSession_OnRacerAdded(void)
{
    s32 *mode = &FIELD(gGameData, 0xb08, s32);
    s32 *count = &FIELD(gGameData, 0xb0c, s32);
    s32 *type = &FIELD(gGameData, 0xb24, s32);
    s32 *netPlayer = &FIELD(gGameData, 0xb64, s32);
    s32 last = *count - 1;

    if (!LocalSession_IsActive() || type[last] != TYPE_NETWORK)
        return;
    type[last] = TYPE_HUMAN;
    if (sLocal.duel || (*mode != MODE_RACE && *mode != MODE_ELIMINATOR))
        return;
    while (*count < MAX_LOCAL_RACERS) {
        ScriptRace_AddRandomAiRacer();
        netPlayer[*count - 1] = *count - 1;     /* the unused session slots */
    }
}

/* ===========================================================================================
 * Input
 * =========================================================================================== */

static s32 held(s32 counter, u32 keys, u32 mask)
{
    return (keys & mask) ? counter + 1 : 0;
}

/* The buttons of controller 2, counted as Pad_Update does, and shared with the first pad where
 * either player may act: pause menu, results, and Start during the race. */
void LocalSession_UpdatePads(void)
{
    Pad *two = &sLocal.pad;
    u32 keys;
    int i;

    if (!LocalSession_IsActive())
        return;
    if (!sLocal.padReady) {
        Pad_ctor((UnkStruct_02036e08 *)two, FALSE);
        sLocal.padReady = 1;
    }
    keys = input_ds_keys(1);
    keys &= ~((keys & 0x40) << 1) & ~((keys & 0x20) >> 1);
    two->a = held(two->a, keys, KEY_A);
    two->b = held(two->b, keys, KEY_B);
    two->r = held(two->r, keys, 0x400);
    two->l = held(two->l, keys, 0x800);
    two->start = held(two->start, keys, KEY_START);
    two->select = held(two->select, keys, 0x004);
    two->x = held(two->x, keys, 0x200);
    two->y = held(two->y, keys, 0x100);
    two->left = held(two->left, keys, 0x20);
    two->right = held(two->right, keys, 0x10);
    two->up = held(two->up, keys, 0x40);
    two->down = held(two->down, keys, 0x80);

    if (!LocalSession_IsRace())
        return;
    if (gRace->paused || gRace->state == 3) {
        s32 *to = &gPad->a;
        const s32 *from = &two->a;
        for (i = 0; i <= &two->down - &two->a; i++) {
            if (to[i] == 0 || from[i] == 1)     /* a new press counts although the other one holds it */
                to[i] = from[i];
        }
    } else if (gPad->start == 0 || two->start == 1) {
        gPad->start = two->start;
    }
}

/* ===========================================================================================
 * Players, cameras and views
 * =========================================================================================== */

static int player_of(const void *racer)
{
    int i;
    for (i = 0; i < LOCAL_PLAYERS; i++) {
        if (racer != NULL && sSplit.racers[i] == racer)
            return i;
    }
    return -1;
}

void LocalPlayer_Enter(LocalContext *saved, const void *racer)
{
    int player = LocalSession_IsRace() ? player_of(racer) : -1;

    saved->player = sLocal.current;
    saved->hud = (s8)LocalHud_Select(player >= 0 ? player : sLocal.current > 0);
    saved->changed = player >= 0;
    if (player < 0)
        return;
    saved->pad = gPad;
    saved->cameras = gRace->cameras;
    saved->fade = gScreenFade;
    sLocal.current = player;
    if (gRace->state != 3)
        gScreenFade = &sSplit.fades[player];
    if (saved->player < 0) {
        sSplit.firstPad = gPad;
        sSplit.first = gRace->cameras;
    }
    gPad = player == 1 ? &sLocal.pad : sSplit.firstPad;     /* also inside of the other's code */
    gRace->cameras = player == 1 ? sSplit.second : sSplit.first;
}

void LocalPlayer_Leave(const LocalContext *saved)
{
    LocalHud_Select(saved->hud);
    if (!saved->changed)
        return;
    sLocal.current = saved->player;
    gPad = saved->pad;
    gRace->cameras = saved->cameras;
    gScreenFade = saved->fade;
}

int LocalPlayer_Current(void)
{
    return sLocal.current > 0 ? sLocal.current : 0;
}

BOOL LocalPlayer_InRacer(void)
{
    return sLocal.current >= 0;
}

void LocalSplit_Init(void)
{
    int found = 0;
    int i;

    memset(&sSplit, 0, sizeof(sSplit));
    if (!LocalSession_IsActive())
        return;
    for (i = 0; i < gRace->racerCount && found < LOCAL_PLAYERS; i++) {
        if (RACER(i)->controllerType == TYPE_HUMAN)
            sSplit.racers[found++] = RACER(i);
    }
    if (found < LOCAL_PLAYERS) {
        sSplit.racers[1] = NULL;
        return;
    }
    for (i = 0; i < LOCAL_PLAYERS; i++) {
        ScreenFade_ctor((UnkStruct_0203c278 *)&sSplit.fades[i]);
        sSplit.section[i] = FIELD(gTrack, 0x158, s32);
    }
    sSplit.second = (CameraManager *)CameraManager_ctor(_Znwm(sizeof(CameraManager)));
    sSplit.second->isFadingIn = 0;
    CameraManager_SetTarget((u8 *)sSplit.second, (s32)sSplit.racers[1]);
    CameraManager_SetCamera((Obj_020103c4_CameraManager_SetCamera *)sSplit.second, 0, 0);
    Racer_InitSounds(sSplit.racers[1]);
    LocalHud_Init(sSplit.racers[1]);
}

void LocalSplit_Shutdown(void)
{
    LocalHud_Shutdown();
    if (sSplit.second != NULL) {
        CameraManager_dtor((void **)sSplit.second);
        _ZdlPv(sSplit.second);
    }
    memset(&sSplit, 0, sizeof(sSplit));
}

BOOL LocalSplit_IsSplit(void)
{
    return sSplit.second != NULL && gRace != NULL && gRace->state != 3;
}

BOOL LocalSplit_IsViewed(const void *racer)
{
    return LocalSplit_IsSplit() && ((const void *)sSplit.second->target == racer ||
                                    (const void *)gRace->cameras->target == racer);
}

const s32 *LocalSplit_GetSecondEye(void)
{
    return LocalSplit_IsSplit() ? (const s32 *)&sSplit.second->view.eye : NULL;
}

/* An eliminated player watches somebody who is still racing. */
static void spectate(CameraManager *cameras, const Racer *own)
{
    const Racer *watched = (const Racer *)cameras->target;
    int i;

    if (!own->isEliminated || (watched != own && !watched->isFinished))
        return;
    for (i = 0; i < gRace->racerCount; i++) {
        if (!RACER(i)->isFinished) {
            CameraManager_SetTarget((u8 *)cameras, (s32)RACER(i));
            CameraManager_ResetCurrent((u8 *)cameras);
            return;
        }
    }
}

/* The part of the track that the target of a camera stands on, with the conditions of
 * Racer_Update: a racer high in the air and the camera of mode 5 keep the last one. */
static void update_section(int player, const CameraManager *cameras)
{
    const u8 *target = (const u8 *)cameras->target;
    if (target != NULL && FIELD(cameras, 0x20, s32) != 5 &&
        (FIELD(target, 0x120, u8) || FIELD(target, 0x1dc, s32) < 0xc8000))
        sSplit.section[player] = FIELD(target, 0x1f0, s32);
}

static void update_hud(int player)
{
    LocalHudState *hud = &sSplit.hud[player];
    const Racer *r = sSplit.racers[player];
    s32 lap = r->completedLaps + 1;

    hud->active = 1;
    hud->position = r->racePosition;
    hud->racerCount = gRace->racerCount;
    hud->lapCount = FIELD(gGameData, 0xb10, s32);
    hud->lap = lap < 1 ? 1 : lap > hud->lapCount && hud->lapCount ? hud->lapCount : lap;
    hud->finished = r->isFinished;
    hud->eliminated = r->isEliminated;
    hud->wrongWay = FIELD(gGameData, 0xbd5, u8) && r->wrongWayFrames > 30 && !r->isFinished;
    hud->health = r->health;
    hud->allStarEnergy = r->allStarEnergy;
    hud->allStarReady = r->allStarEnergy >= 10000;
    hud->allStarActive = r->allStarTimer > 0;
    hud->character = r->character;
    hud->itemType = r->heldPickup;
    hud->itemCount = r->pickupCount;
    hud->raceTime = r->raceTime;
    hud->timer = Race_GetTimer((s32)gRace);
    hud->boostTimer = r->initialBoostTimer;
    hud->fade = sSplit.fades[player].level / 31;
    hud->fadeToBlack = sSplit.fades[player].colour == 0;
    hud->viewX = 0;
    hud->viewY = LocalSplit_IsSplit() ? player * 240 : 0;
    hud->viewW = 640;
    hud->viewH = LocalSplit_IsSplit() ? 240 : 480;
}

/* Every game step, after the update of the first camera. */
void LocalSplit_UpdateCamera(void)
{
    u8 *list = (u8 *)gRenderList;
    CameraView view;
    fx32 fovy;
    int i;

    if (sSplit.second == NULL)
        return;
    if (gRace->state != 3) {
        spectate(gRace->cameras, sSplit.racers[0]);
        spectate(sSplit.second, sSplit.racers[1]);
        /* The update stores its result in the render list, where the first view stays. */
        memcpy(&view, list + 0x2060, 0x24);
        fovy = gDisplay->fovy;
        CameraManager_Update((UnkStruct_0200ffa4_CameraManager_Update *)sSplit.second);
        memcpy(list + 0x2060, &view, 0x24);
        gDisplay->fovy = fovy;
        Display_UpdateProjection(gDisplay);
        update_section(1, sSplit.second);
    }
    update_section(0, gRace->cameras);
    if (gRace->state == 3)
        Track_SetVisibleSection((void *)gTrack, sSplit.section[0]);
    for (i = 0; i < LOCAL_PLAYERS; i++) {
        ScreenFade_Draw(&sSplit.fades[i], 1);   /* advances the fade; it draws nothing itself */
        update_hud(i);
    }
}

const LocalHudState *LocalSession_GetHud(int player)
{
    return &sSplit.hud[player & 1];
}

/* A view is twice as wide as the original for its height. The vertical angle is reduced to three
 * quarters so that the horizontal one does not become extreme. */
void LocalSplit_Projection(s32 *sine, s32 *cosine, s32 *aspect)
{
    (void)cosine;
    if (gLocalView != 0) {
        *sine = *sine * 3 / 4;
        *aspect *= 2;
    }
}

/* An object seen in both views is animated only once. Its two spare bytes hold the frame. */
s32 LocalSplit_StepsFor(void *drawable, s32 steps)
{
    u16 *drawn = &FIELD(drawable, 6, u16);
    if (gLocalView == 0)
        return steps;
    if (*drawn == sSplit.stamp)
        return 0;
    *drawn = sSplit.stamp;
    return steps;
}

static void draw_view(void *list, s32 steps, int player, CameraManager *cameras)
{
    CameraManager *first = gRace->cameras;
    u8 *game = (u8 *)list + 0x2060;
    CameraView saved;
    fx32 fovy = gDisplay->fovy;

    memcpy(&saved, game, 0x24);
    memcpy(game, &cameras->view, 0x24);
    gDisplay->fovy = FX_Mul(cameras->view.fov, 0x47);
    gRace->cameras = cameras;
    if (sSplit.section[player] >= 0)
        Track_SetVisibleSection((void *)gTrack, sSplit.section[player]);
    gLocalView = player + 1;
    gfx3d_set_viewport(0, player * 240, 640, 240);
    RenderList_Draw(list, steps);
    LocalHud_KeepView(player);
    gRace->cameras = first;
    gDisplay->fovy = fovy;
    memcpy(game, &saved, 0x24);
}

/* The two 3D views, then the last layer (HUD sprites, messages) once over the whole screen. */
void LocalSplit_Draw(void *list, s32 steps)
{
    if (!LocalSplit_IsSplit()) {
        RenderList_Draw(list, steps);
        return;
    }
    sSplit.stamp++;
    gLocalFirstLayer = 0;
    gLocalLastLayer = 2;
    draw_view(list, steps, 0, gRace->cameras);
    draw_view(list, steps, 1, sSplit.second);
    gLocalView = 0;
    gLocalFirstLayer = gLocalLastLayer = 3;
    gfx3d_set_viewport(0, 0, 640, 480);
    RenderList_Draw(list, steps);
    gLocalFirstLayer = 0;
}

/* ===========================================================================================
 * Rules of the network modes with two players on one console
 *
 * In the original every console judges its own racer and hears about the others by message. Here
 * both humans, and the computer racers, are judged in the same place with the same conditions.
 * =========================================================================================== */

BOOL LocalSession_AreHumansFinished(void)
{
    if (!LocalSession_IsRace())
        return TRUE;
    return sSplit.racers[0]->isFinished && sSplit.racers[1]->isFinished;
}

void LocalMode_SendResults(void)
{
    int i;
    for (i = 0; i < LOCAL_PLAYERS; i++) {
        if (sSplit.racers[i] != NULL && sSplit.racers[i]->isFinished)
            Race_SendRacerResult(gRace, sSplit.racers[i]);
    }
}

/* Frames between the finish of the second player and the results, which show only the first view. */
#define FINISH_FRAMES 150

/* Every player sees the finish sign and the place in the own view. TRUE once both are done and
 * had the time to see it. */
static BOOL humans_are_done(void)
{
    int i;
    for (i = 0; i < LOCAL_PLAYERS; i++) {
        const Racer *r = sSplit.racers[i];
        if (r->isFinished && !sSplit.placeShown[i]) {
            sSplit.placeShown[i] = 1;
            sSplit.finishWait = FINISH_FRAMES;
            LocalHud_ShowPlace(i, r->racePosition);
        }
    }
    return LocalSession_AreHumansFinished() && --sSplit.finishWait <= 0;
}

/* At the end the computer racers that are still on the way get their times estimated, as in a race
 * of one player. */
BOOL LocalMode_IsRaceOver(void)
{
    s32 last = 0;
    int i;

    if (!humans_are_done())
        return FALSE;
    for (i = 0; i < LOCAL_PLAYERS; i++) {
        if (sSplit.racers[i]->raceTime > last)
            last = sSplit.racers[i]->raceTime;
    }
    GameMode_EstimateAiFinishTimes(NULL, (void *)last);
    for (i = 0; i < gRace->racerCount; i++) {
        if (!RACER(i)->isFinished)
            Racer_FinishRace(RACER(i), 1, 0);
    }
    return TRUE;
}

/* GameMode_UpdateTimeWarning, but for either human. */
static void warn_about_time(void *mode)
{
    u32 before = FIELD(mode, 4, u32);
    u32 now = Race_GetTimer((s32)gRace);

    FIELD(mode, 4, u32) = now;
    if (before >= 300 && now < 300)
        Hud_QueueMessage((s32)gRace->hud, 0x5af27599, 120);
}

/* Common end of the eliminator and battle updates. */
static void open_results(void *mode, s32 startOffset)
{
    Race_SetState((UnkStruct_02030c44_Race_SetState *)gRace, 3);
    Hud_HideOverlays();
    ResultsPanel_Open(gRace->resultsPanel, sSplit.racers[0]->racePosition);
    FIELD(mode, startOffset, u32) = *(vu32 *)DSSHARED(0x02fffc3c);
}

static void finish_last_racer(s32 racing, s32 extraTime)
{
    int i;
    if (racing > 1)
        return;
    for (i = 0; i < gRace->racerCount; i++) {
        if (!RACER(i)->isFinished) {
            Racer_AddRaceTime(RACER(i), extraTime);
            Racer_FinishRace(RACER(i), 1, 0);
        }
    }
}

/* An eliminated human leaves the track while the other one goes on. */
static void remove_player(Racer *r)
{
    r->isHidden = 1;
    FIELD(r, 0x7e8, u8) = 0;
    if (Race_CountStillRacing(gRace) > 1)
        Hud_QueueNameMessage((s32)gRace->hud, 0xe35153f9, r->netPlayer - 100, 60);
}

static void eliminate(Racer *r)
{
    s32 pitch = 0x1000;

    Racer_FinishRace(r, 1, 1);
    FIELD(r, 0x810, u8) = 0;
    r->isEliminated = 1;
    if (r->controllerType == TYPE_HUMAN) {
        remove_player(r);
        STAudio_Play((const char *)0xc1489c3f, 0, 0);
    } else {
        r->isHidden = 1;
        FIELD(r, 0x7e8, u8) = 0;
        STAudio_SetFreqOffset(0x919ec5a3, (const UnkVal_0205e214 *)&pitch);
        STAudio_Play((const char *)0x919ec5a3, 0, 0);
    }
}

BOOL LocalMode_UpdateEliminator(void *mode)
{
    s32 racing;
    int i;

    if (!LocalSession_IsRace())
        return FALSE;
    racing = Race_CountStillRacing(gRace);
    for (i = 0; i < LOCAL_PLAYERS; i++) {
        Racer *r = sSplit.racers[i];
        s32 behind = gRace->racerCount - r->racePosition;
        RacerCounters_Set((UnkStruct_020208e0 *)((u8 *)r + 0x7b4), 6, behind, 1);
        RacerCounters_Set((UnkStruct_020208e0 *)((u8 *)r + 0x7b4), 10, behind, 1);
    }
    finish_last_racer(racing, FIELD(gGameData, 0xb20, s32));
    if (LocalSession_AreHumansFinished()) {
        /* Nobody is left to watch: the computer racers keep their present order. */
        for (i = 0; i < gRace->racerCount; i++) {
            if (!RACER(i)->isFinished) {
                Racer_AddRaceTime(RACER(i), (gRace->racerCount - RACER(i)->racePosition + 1) * 100);
                Racer_FinishRace(RACER(i), 1, 0);
            }
        }
        if (humans_are_done())
            open_results(mode, 0x10);
    } else {
        humans_are_done();              /* the sign of the one who is out */
        for (i = 0; i < LOCAL_PLAYERS; i++) {
            const Racer *r = sSplit.racers[i];
            if (!r->isFinished && racing == r->racePosition) {
                warn_about_time(mode);
                break;
            }
        }
    }
    return TRUE;
}

/* The timer of the eliminator ran out: the last racer leaves, unless the previous elimination is
 * less than half a period ago. */
BOOL LocalMode_TimeOutEliminator(void *mode)
{
    s32 period = FIELD(gGameData, 0xb20, s32);
    s32 racing;
    int i;

    if (!LocalSession_IsRace())
        return FALSE;
    racing = Race_CountStillRacing(gRace);
    for (i = 0; i < gRace->racerCount && racing > 1; i++) {
        Racer *r = RACER(i);
        if (!r->isFinished && r->racePosition >= racing &&
            r->raceTime - FIELD(mode, 0xc, s32) >= period / 2) {
            FIELD(mode, 0xc, s32) = r->raceTime;
            eliminate(r);
            break;
        }
    }
    Race_SetTimer((s32)gRace, period, 1);
    return TRUE;
}

BOOL LocalMode_UpdateBattle(void *mode)
{
    const s32 *health = &FIELD(mode, 0x10, s32);
    int i;

    if (!LocalSession_IsRace())
        return FALSE;
    finish_last_racer(Race_CountStillRacing(gRace), 0x708);
    NetBattleMode_SortRanking((UnkStruct_020247d0 *)mode);
    for (i = 0; i < LOCAL_PLAYERS; i++) {
        Racer *r = sSplit.racers[i];
        RacerCounters_Set((UnkStruct_020208e0 *)((u8 *)r + 0x7b4), 6, health[r->gridIndex], 1);
        RacerCounters_Set((UnkStruct_020208e0 *)((u8 *)r + 0x7b4), 10, health[r->gridIndex], 1);
        if (r->isEliminated && !r->isHidden)
            remove_player(r);
    }
    if (humans_are_done())
        open_results(mode, 0x20);
    return TRUE;
}
