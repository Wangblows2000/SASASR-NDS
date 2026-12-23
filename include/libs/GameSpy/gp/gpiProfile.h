#ifndef LIBS_GAMESPY_GP_GPIPROFILE_H
#define LIBS_GAMESPY_GP_GPIPROFILE_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/gp/gpiConnect.h"
#include "libs/GameSpy/gp/types.h"

typedef struct GPIBuddyStatus GPIBuddyStatus;
typedef struct GPIBuddyStatusInfo GPIBuddyStatusInfo;
typedef struct GPIInfoCache GPIInfoCache;
typedef struct GPIOperation GPIOperation;
typedef struct GPIProfile GPIProfile;
typedef struct GPIProfileMapData GPIProfileMapData;
typedef struct W36Obj W36Obj;

struct GPIProfile {
    /* 000 */ GPProfile profileId;  /* hash key */
    /* 004 */ int userId;
    /* 008 */ GPIBuddyStatus *buddyStatus;  /* a buddy has exactly one of these two */
    /* 00c */ GPIBuddyStatusInfo *buddyStatusInfo;
    /* 010 */ GPIInfoCache *cache;
    /* 014 */ char *authSig;  /* signature of a buddy request, 32 characters */
    /* 018 */ int requestCount;  /* open buddy requests of this profile */
    /* 01c */ char *peerSig;  /* \sig\ of \pi\, used in the peer \auth\ message */
};

typedef GPIBool (*gpiProfileMapFunc)(GPConnection *connection, GPIProfile *profile, void *udata);

struct GPIProfileMapData {
    /* 000 */ GPConnection *connection;
    /* 004 */ gpiProfileMapFunc func;
    /* 008 */ void *data;
};

struct W36Obj {
    u8 *ctx;
};

#ifdef __cplusplus
extern "C" {
#endif

extern char data_02111040[];
extern char data_02111048[];
extern char data_02111078[];
extern char data_02111084[];
extern char data_02111094[];

s32 gpiProfilesTableHash(s32 *p, s32 n);
s32 gpiProfilesTableCompare(u8 *p0, u8 *p1);
void gpiProfilesTableFree(GPIProfile *o);
s32 gpiInitProfiles(u8 *p0);
int gpiProcessNewProfile(u8 **p, GPIOperation *node, const char *msg);
void *gpiProfileListAdd(W36Obj *o, s32 id);
BOOL gpiGetProfile(W36Obj *o, s32 id, void **out);
int gpiProcessDeleteProfile(u8 **p, GPIOperation *r, const char *s);
void gpiRemoveProfileByID(W36Obj *o, s32 id);
void gpiRemoveProfile(u8 *p0, s32 p1);
s32 gpiCheckProfileForUser(s32 p0, u8 *p1, u8 *p2);
s32 gpiFindProfileByUser(W36Obj *o, s32 a, s32 b, void **out);
void gpiProfileMapCallback(s32 p0, u8 *p1);
BOOL gpiProfileMap(W36Obj *o, void *cb, void *arg);
s32 gpiCheckForBuddy(s32 p0, u8 *p1, u8 *p2);
void *gpiFindBuddy(void *p, s32 key);
void gpiRemoveBuddyStatus(u8 *p0);
void gpiRemoveBuddyStatusInfo(u8 *p0);
s32 gpiCanFreeProfile(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GP_GPIPROFILE_H */
