#include <nitro/types.h>
#include "libs/GameSpy/gp/gpiProfile.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/common/hashtable.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/gp/gpiCallback.h"
#include "libs/GameSpy/gp/gpiInfo.h"
#include "libs/GameSpy/gp/gpiOperation.h"
#include "libs/GameSpy/gp/gpiUtility.h"
#include "libs/GameSpy/gp/types.h"
#include "libs/GameSpy/gt2/gt2Message.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/strtoul.h"

typedef struct Find_020a9e44 Find_020a9e44;
typedef struct UnkStruct_020a9ee0 UnkStruct_020a9ee0;
typedef struct W36Rec W36Rec;
typedef struct W36RecTab W36RecTab;

struct UnkStruct_020a9ee0 {
    s32 key;
    void *found;
};

struct Find_020a9e44 {
    s32 a;
    s32 b;
    void **out;
    s32 found;
};

struct W36Rec {
    s32 id;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
};

struct W36RecTab {
    void *tab;
    s32 count;
};

#pragma thumb on

s32 gpiProfilesTableHash(s32 *p, s32 n) {
    return *p % n;
}

s32 gpiProfilesTableCompare(u8 *p0, u8 *p1) {
    return (*(u32 *)p0 - *(u32 *)p1);
}

void gpiProfilesTableFree(GPIProfile *o) {
    if (o->buddyStatus != 0) {
        gsifree((s32)o->buddyStatus->statusString);
        o->buddyStatus->statusString = 0;
        gsifree((s32)o->buddyStatus->locationString);
        o->buddyStatus->locationString = 0;
        gsifree((s32)o->buddyStatus);
        o->buddyStatus = 0;
    }
    if (o->buddyStatusInfo != 0) {
        gsifree((s32)o->buddyStatusInfo->richStatus);
        o->buddyStatusInfo->richStatus = 0;
        gsifree((s32)o->buddyStatusInfo->gameType);
        o->buddyStatusInfo->gameType = 0;
        gsifree((s32)o->buddyStatusInfo->gameVariant);
        o->buddyStatusInfo->gameVariant = 0;
        gsifree((s32)o->buddyStatusInfo->gameMapName);
        o->buddyStatusInfo->gameMapName = 0;
        if (o->buddyStatusInfo->extendedInfoKeys != 0) {
            ArrayFree(o->buddyStatusInfo->extendedInfoKeys);
            o->buddyStatusInfo->extendedInfoKeys = 0;
        }
        gsifree((s32)o->buddyStatusInfo);
        o->buddyStatusInfo = 0;
    }
    gpiFreeInfoCache(o);
    gsifree((s32)o->authSig);
    o->authSig = 0;
    gsifree((s32)o->peerSig);
    o->peerSig = 0;
}

s32 gpiInitProfiles(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    *(u32 *)((u8 *)t0 + 0x5d0) = 0;
    *(u32 *)((u8 *)t0 + 0x5cc) = 0;
    s32 t1 = (s32)TableNew(0x20, 4, (void *)(u32)gpiProfilesTableHash, (void *)(u32)gpiProfilesTableCompare, (void *)(u32)gpiProfilesTableFree);
    *(u32 *)((u8 *)t0 + 0x5c8) = t1;
    s32 v2 = 0;
    if (*(u32 *)((u8 *)t0 + 0x5c8) != 0) {
        v2 = 1;
    }
    return v2;
}

int gpiProcessNewProfile(u8 **p, GPIOperation *node, const char *msg) {
    char buf[0x10];
    GPICallback h;
    GTI2Socket *r;
    s32 v;
    int ret;
    if (gpiCheckForError(p, msg, 1))
        return 4;
    if (strncmp(msg, data_02111040, 5) != 0) {
        gpiSetError((u8 *)p, 1, (s32)data_02111048);
        gpiCallErrorCallback(p, 3, 1);
        return 3;
    }
    if (!gpiValueForKey(msg, data_02111078, buf, 0x10)) {
        gpiSetError((u8 *)p, 1, (s32)data_02111048);
        gpiCallErrorCallback(p, 3, 1);
        return 3;
    }
    v = ((int (*)(const char *))atoi)(buf);
    h = node->callback;
    if (h.callback != 0) {
        r = ((void * (*)(u32))gsimalloc)(8);
        if (r == 0) {
            gpiSetErrorString((u8 *)p, (s32)data_02111084);
            return 1;
        }
        r->ip = v;
        r->socket = 0;
        ret = gpiAddCallback(p, h, r, (u8 *)node, 0);
        if (ret != 0)
            return ret;
    }
    gpiRemoveOperation(p, node);
    return 0;
}

#pragma thumb reset

/* 0x20-byte record keyed by id (table at ctx+0x5c8) */

#define W36_RECTAB(o) ((W36RecTab *)((o)->ctx + 0x5c8))

#pragma thumb on

void *gpiProfileListAdd(W36Obj *o, s32 id) {
    W36RecTab *t = W36_RECTAB(o);
    void *r;
    if (id <= 0) {
        return 0;
    }
    if (gpiGetProfile(o, id, &r)) {
        return r;
    }
    {
        GPIProfile k = {0};
        k.profileId = id;
        k.userId = 0;
        k.cache = 0;
        k.authSig = 0;
        k.peerSig = 0;
        k.requestCount = 0;
        TableEnter(t->tab, &k);
    }
    t->count++;
    if (gpiGetProfile(o, id, &r)) {
        return r;
    }
    return 0;
}

#pragma thumb reset

/* 0x20-byte record keyed by id (table at ctx+0x5c8) */

#pragma thumb on

BOOL gpiGetProfile(W36Obj *o, s32 id, void **out) {
    W36Rec k;
    void *r;
    u8 *ctx = o->ctx;
    k.id = id;
    r = (void *)TableLookup(((W36RecTab *)(ctx + 0x5c8))->tab, (s32)&k);
    if (out != 0) {
        *out = r;
    }
    if (r != 0) {
        return TRUE;
    }
    return FALSE;
}

int gpiProcessDeleteProfile(u8 **p, GPIOperation *r, const char *s) {
    u8 *o = *p;
    GPICallback h;
    GTI2Socket *x;
    int ret;
    if (gpiCheckForError(p, s, 1)) {
        return 4;
    }
    if (strncmp(s, data_02111094, 5) != 0) {
        gpiSetError((u8 *)p, 1, (s32)data_02111048);
        gpiCallErrorCallback(p, 3, 1);
        return 3;
    }
    h = r->callback;
    if (h.callback != 0) {
        x = ((void * (*)(u32))gsimalloc)(8);
        if (x == 0) {
            gpiSetErrorString((u8 *)p, (s32)data_02111084);
            return 1;
        }
        x->ip = *(u32 *)(o + 0x1a0);
        x->socket = 0;
        ret = gpiAddCallback(p, h, x, (u8 *)r, 0);
        if (ret != 0) {
            return ret;
        }
    }
    gpiRemoveOperation(p, r);
    return 0;
}

#pragma thumb reset

/* 0x20-byte record keyed by id (table at ctx+0x5c8) */

#pragma thumb on

void gpiRemoveProfileByID(W36Obj *o, s32 id) {
    u8 *ctx = o->ctx;
    void *r;
    if (gpiGetProfile(o, id, &r)) {
        TableRemove(((W36RecTab *)(ctx + 0x5c8))->tab, (s32)r);
    }
}

void gpiRemoveProfile(u8 *p0, s32 p1) {
    ((s32 (*)())TableRemove)(*(u32 *)((u8 *)*(u32 *)p0 + 0x5c8), p1, *(u32 *)p0);
}

s32 gpiCheckProfileForUser(s32 p0, u8 *p1, u8 *p2) {
    s32 t0 = *(u32 *)((u8 *)p1 + 0x10);
    if (t0 != 0) {
        s32 t1 = strcmp((const char *)(*(u32 *)p2), (const char *)(*(u32 *)t0));
        if (t1 == 0) {
            s32 t2 = strcmp((const char *)*(u32 *)((u8 *)p2 + 0x4), (const char *)*(u32 *)((u8 *)t0 + 0x8));
            if (t2 == 0) {
                *(u32 *)*(u32 *)((u8 *)p2 + 0x8) = (u32)p1;
                *(u32 *)((u8 *)p2 + 0xc) = 1;
                return 0;
            }
        }
    }
    return 1;
}

#pragma thumb reset

/* 0x20-byte record keyed by id (table at ctx+0x5c8) */

#pragma thumb on

s32 gpiFindProfileByUser(W36Obj *o, s32 a, s32 b, void **out) {
    Find_020a9e44 f;
    f.a = a;
    f.b = b;
    f.found = 0;
    f.out = out;
    gpiProfileMap(o, gpiCheckProfileForUser, &f);
    if (f.found == 0) {
        *out = 0;
    }
    return 0;
}

void gpiProfileMapCallback(s32 p0, u8 *p1) {
    ((s32 (*)())*(u32 *)((u8 *)p1 + 0x4))(*(u32 *)p1, p0, *(u32 *)((u8 *)p1 + 0x8));
}

#pragma thumb reset

/* 0x20-byte record keyed by id (table at ctx+0x5c8) */

#pragma thumb on

BOOL gpiProfileMap(W36Obj *o, void *cb, void *arg) {
    GPIProfileMapData it;
    u8 *ctx = o->ctx;
    it.connection = (GPConnection *)o;
    it.func = cb;
    it.data = arg;
    if (TableMapSafe2(((W36RecTab *)(ctx + 0x5c8))->tab, ((s32 (*)(void *, void *))gpiProfileMapCallback), &it) == 0) {
        return TRUE;
    }
    return FALSE;
}

s32 gpiCheckForBuddy(s32 p0, u8 *p1, u8 *p2) {
    s32 t0 = *(u32 *)((u8 *)p1 + 0x8);
    if (t0 != 0) {
        if (*(u32 *)p2 == *(u32 *)t0) {
            *(u32 *)((u8 *)p2 + 0x4) = (u32)p1;
            return 0;
        }
    }
    s32 t1 = *(u32 *)((u8 *)p1 + 0xc);
    if (t1 != 0) {
        if (*(u32 *)p2 == *(u32 *)t1) {
            *(u32 *)((u8 *)p2 + 0x4) = (u32)p1;
            return 0;
        }
    }
    return 1;
}

void *gpiFindBuddy(void *p, s32 key) {
    UnkStruct_020a9ee0 s;
    s.key = key;
    s.found = NULL;
    gpiProfileMap(p, gpiCheckForBuddy, &s);
    return s.found;
}

void gpiRemoveBuddyStatus(u8 *p0) {
    gsifree(*(u32 *)((u8 *)p0 + 0xc));
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    gsifree(t0);
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    gsifree((s32)p0);
}

void gpiRemoveBuddyStatusInfo(u8 *p0) {
    gsifree(*(u32 *)((u8 *)p0 + 0x8));
    s32 t0 = *(u32 *)((u8 *)p0 + 0xc);
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    gsifree(t0);
    s32 t1 = *(u32 *)((u8 *)p0 + 0x10);
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    gsifree(t1);
    s32 t2 = *(u32 *)((u8 *)p0 + 0x14);
    *(u32 *)((u8 *)p0 + 0x10) = 0;
    gsifree(t2);
    s32 t3 = *(u32 *)((u8 *)p0 + 0x38);
    *(u32 *)((u8 *)p0 + 0x14) = 0;
    ArrayFree((DArrayImplementation *)t3);
    *(u32 *)((u8 *)p0 + 0x38) = 0;
    gsifree((s32)p0);
}

s32 gpiCanFreeProfile(u8 *p0) {
    if ((s32)p0 != 0) {
        if (*(u32 *)((u8 *)p0 + 0x10) == 0) {
            if (*(u32 *)((u8 *)p0 + 0x8) == 0) {
                if (*(u32 *)((u8 *)p0 + 0xc) == 0) {
                    if (*(u32 *)((u8 *)p0 + 0x1c) == 0) {
                        if (*(u32 *)((u8 *)p0 + 0x14) == 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

#pragma thumb reset

