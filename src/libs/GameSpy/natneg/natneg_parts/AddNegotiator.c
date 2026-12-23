#include <nitro/types.h>
#include "base.h"

typedef struct SOCKADDR_IN SOCKADDR_IN;
typedef struct UnkStruct_020af928_g UnkStruct_020af928_g;
typedef struct _NATNegotiator _NATNegotiator;

typedef enum NegotiateState {
    ns_initsent = 0,
    ns_initack = 1,
    ns_connectping = 2,
    ns_finished = 3,
    ns_canceled = 4,
    ns_reportsent = 5,
    ns_reportack = 6
} NegotiateState;

typedef enum NegotiateResult {
    nr_success = 0,
    nr_deadbeatpartner = 1,
    nr_inittimeout = 2,
    nr_pingtimeout = 3,
    nr_unknownerror = 4,
    nr_noresult = 5
} NegotiateResult;

typedef s32 SOCKET;

struct SOCKADDR_IN {
    /* 000 */ u8 len;  /* set to the address size by the wrappers (8) */
    /* 001 */ u8 family;  /* AF_INET */
    /* 002 */ u16 port;  /* network byte order */
    /* 004 */ u32 addr;  /* network byte order */
};

typedef void (*NegotiateProgressFunc)(NegotiateState state, void *userdata);

typedef void (*NegotiateCompletedFunc)(NegotiateResult result, SOCKET gamesocket, SOCKADDR_IN *remoteaddr, void *userdata);

struct _NATNegotiator {
    /* 000 */ SOCKET negotiateSock;  /* own UDP socket, -1 when closed or handed to the user */
    /* 004 */ SOCKET gameSock;  /* socket of the game (GT2) or -1 */
    /* 008 */ s32 cookie;  /* key of the pair */
    /* 00c */ s32 clientindex;  /* 0 or 1 */
    /* 010 */ NegotiateState state;
    /* 014 */ BOOL initAckRecv[4];  /* index porttype */
    /* 024 */ s32 retryCount;
    /* 028 */ s32 maxRetryCount;
    /* 02c */ u32 retryTime;  /* time of the next action, ms */
    /* 030 */ u32 guessedIP;  /* network order; first the server's guess, then the ping source */
    /* 034 */ u16 guessedPort;  /* host order */
    /* 036 */ u8 gotRemoteData;  /* a ping of the partner arrived */
    /* 037 */ u8 sendGotRemoteData;  /* a ping with gotRemoteData set was sent */
    /* 038 */ NegotiateProgressFunc progressCallback;
    /* 03c */ NegotiateCompletedFunc completedCallback;
    /* 040 */ void *userdata;
    /* 044 */ NegotiateResult result;
    /* 048 */ SOCKET resultSocket;
    /* 04c */ SOCKADDR_IN resultRemoteAddr;
};

struct UnkStruct_020af928_g { s32 list; };

#pragma thumb on

extern UnkStruct_020af928_g sStatics_natneg;
s32 ArrayNew(s32, s32, s32);
void ArrayAppend(s32, void *);
s32 ArrayLength(s32);
_NATNegotiator *ArrayNth(s32, s32);

_NATNegotiator *AddNegotiator(void) {
    _NATNegotiator e = {0};
    if (sStatics_natneg.list == 0) {
        sStatics_natneg.list = ArrayNew(0x54, 4, 0);
    }
    ArrayAppend(sStatics_natneg.list, &e);
    return ArrayNth(sStatics_natneg.list, ArrayLength(sStatics_natneg.list) - 1);
}

#pragma thumb reset
