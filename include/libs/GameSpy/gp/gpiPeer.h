#ifndef LIBS_GAMESPY_GP_GPIPEER_H
#define LIBS_GAMESPY_GP_GPIPEER_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/gp/gpiBuffer.h"
#include "libs/GameSpy/gp/gpiCallback.h"
#include "libs/GameSpy/gp/gpiConnect.h"
#include "libs/GameSpy/gp/types.h"

typedef struct Conn_020a8d0c Conn_020a8d0c;
typedef struct GPCheckResponseArg GPCheckResponseArg;
typedef struct GPDeleteProfileResponseArg GPDeleteProfileResponseArg;
typedef struct GPErrorArg GPErrorArg;
typedef struct GPFindPlayerMatch GPFindPlayerMatch;
typedef struct GPFindPlayersResponseArg GPFindPlayersResponseArg;
typedef struct GPGetBuddyStatusInfoKeysArg GPGetBuddyStatusInfoKeysArg;
typedef struct GPIBuffer GPIBuffer;
typedef struct GPICallback GPICallback;
typedef struct GPIFindBuddyData GPIFindBuddyData;
typedef struct GPIFindProfileByUserData GPIFindProfileByUserData;
typedef struct GPIPeer GPIPeer;
typedef struct GPIPeerOp GPIPeerOp;
typedef struct GPIPeerOpQueue GPIPeerOpQueue;
typedef struct GPIProfile GPIProfile;
typedef struct GPIsValidEmailResponseArg GPIsValidEmailResponseArg;
typedef struct GPNewProfileResponseArg GPNewProfileResponseArg;
typedef struct GPNewUserResponseArg GPNewUserResponseArg;
typedef struct GPProfileSearchMatch GPProfileSearchMatch;
typedef struct GPRecvBuddyAuthArg GPRecvBuddyAuthArg;
typedef struct GPRecvBuddyMessageArg GPRecvBuddyMessageArg;
typedef struct GPRecvBuddyRequestArg GPRecvBuddyRequestArg;
typedef struct GPRecvBuddyRevokeArg GPRecvBuddyRevokeArg;
typedef struct GPRecvBuddyStatusArg GPRecvBuddyStatusArg;
typedef struct GPRegisterCdKeyResponseArg GPRegisterCdKeyResponseArg;
typedef struct GPRegisterUniqueNickResponseArg GPRegisterUniqueNickResponseArg;
typedef struct GPSuggestUniqueNickResponseArg GPSuggestUniqueNickResponseArg;
typedef struct GPUniqueMatch GPUniqueMatch;
typedef struct GP_020a911c GP_020a911c;
typedef struct GTI2Socket GTI2Socket;
typedef struct UnkList_020a9a44 UnkList_020a9a44;
typedef struct UnkNode_020a99f8 UnkNode_020a99f8;
typedef struct Ver_020a97a0 Ver_020a97a0;

#define GP_NICK_LEN             31
#define GP_UNIQUENICK_LEN       21
#define GP_EMAIL_LEN            51
#define GP_PASSWORD_LEN         31
#define GP_PASSWORDENC_LEN      45
#define GP_CDKEY_LEN            65
#define GP_FIRSTNAME_LEN        31
#define GP_LASTNAME_LEN         31
#define GP_HOMEPAGE_LEN         76
#define GP_ZIPCODE_LEN          11
#define GP_COUNTRYCODE_LEN      3
#define GP_PLACE_LEN            128
#define GP_AIMNAME_LEN          51
#define GP_AUTHTOKEN_LEN        256
#define GP_PARTNERCHALLENGE_LEN 256
#define GP_REASON_LEN           1025
#define GP_STATUS_STRING_LEN    256
#define GP_LOCATION_STRING_LEN  256
#define GP_LOGIN_TICKET_LEN     25
#define GP_ERROR_STRING_LEN     256
#define GPI_READ_SIZE           0x800       /* buffer growth step */
#define GPI_KEY_VALUE_LEN       512         /* gpiReadKeyAndValue key and value buffers */
#define GPI_PEER_TIMEOUT        10000
#define GPI_SEARCH_TIMEOUT      60000       /* ms */
#define GPI_KEEPALIVE_TIMEOUT   120000      /* ms, then \ka\ is sent */
#define GPI_RANDOM_SEED         0x79707367  /* "gspy", for password and CD key encoding */
#define GPI_CM_PORT             29900
#define GPI_SM_PORT             29901
#define GPI_PEER_PORT           6500        /* first UDP port tried, 100 ports */

typedef enum GPIPeerState {
    GPI_PEER_NOT_CONNECTED = 100,
    GPI_PEER_GETTING_SIG = 101,
    GPI_PEER_GOT_SIG = 102,
    GPI_PEER_CONNECTING = 103,
    GPI_PEER_WAITING = 104,
    GPI_PEER_CONNECTED = 105,
    GPI_PEER_DISCONNECTED = 106
} GPIPeerState;

struct GPCheckResponseArg {
    /* 000 */ GPResult result;
    /* 004 */ GPProfile profile;
};

struct GPDeleteProfileResponseArg {
    /* 000 */ GPResult result;
    /* 004 */ GPProfile profile;
};

struct GPErrorArg {
    /* 000 */ GPResult result;
    /* 004 */ GPErrorCode errorCode;
    /* 008 */ char *errorString;
    /* 00c */ GPEnum fatal;
};

struct GPFindPlayerMatch {
    /* 000 */ GPProfile profile;
    /* 004 */ char nick [31];
    /* 023 */ u8 pad_23[0x1];
    /* 024 */ GPEnum status;
    /* 028 */ char statusString [256];
};

struct GPFindPlayersResponseArg {
    /* 000 */ GPResult result;
    /* 004 */ int productID;
    /* 008 */ int numMatches;
    /* 00c */ GPFindPlayerMatch *matches;
};

struct GPGetBuddyStatusInfoKeysArg {
    /* 000 */ GPProfile profile;
    /* 004 */ char **keys;
    /* 008 */ char **values;
    /* 00c */ int numKeys;
};

struct GPIFindBuddyData {
    /* 000 */ int buddyIndex;
    /* 004 */ GPIProfile *profile;
};

struct GPIFindProfileByUserData {
    /* 000 */ char *nick;
    /* 004 */ char *email;
    /* 008 */ GPIProfile **profile;
    /* 00c */ GPIBool found;
};

struct GPIPeerOpQueue {
    /* 000 */ GPIPeerOp *opList;
    /* 004 */ GPIPeerOp *first;
    /* 008 */ GPIPeerOp *last;
};

struct GPIPeer {
    /* 000 */ int state;  /* GPIPeerState */
    /* 004 */ GPIBool initiated;  /* we opened it */
    /* 008 */ u32 ip;
    /* 00c */ u16 port;
    /* 00e */ u8 pad_e[0x2];
    /* 010 */ GPProfile profile;  /* 10 -1 until an incoming peer has sent \auth\ */
    /* 014 */ s32 timeout;  /* time() value + 10000 */
    /* 018 */ int nackCount;  /* second \anack\ ends the attempt */
    /* 01c */ GPIBuffer inputBuffer;
    /* 02c */ GPIBuffer outputBuffer;
    /* 03c */ DArray messages;  /* GPIMessage elements */
    /* 040 */ GPIPeerOpQueue peerOpQueue;
    /* 04c */ struct GPIPeer *pnext;
};

typedef void (*GPCallback)(GPConnection *connection, void *arg, void *param);

struct GPIPeerOp {
    /* 000 */ int state;  /* 2 = finished, no timeout check */
    /* 004 */ void *userData;
    /* 008 */ GPCallback callback;
    /* 00c */ struct GPIPeerOp *next;
    /* 010 */ int type;  /* GPI_BM_KEYS_REQUEST (0x68) */
    /* 014 */ u32 timeout;  /* current_time() value */
};

struct GPIsValidEmailResponseArg {
    /* 000 */ GPResult result;
    /* 004 */ char email [51];
    /* 037 */ u8 pad_37[0x1];
    /* 038 */ GPEnum isValid;
};

struct GPNewProfileResponseArg {
    /* 000 */ GPResult result;
    /* 004 */ GPProfile profile;
};

struct GPNewUserResponseArg {
    /* 000 */ GPResult result;
    /* 004 */ GPProfile profile;
};

struct GPProfileSearchMatch {
    /* 000 */ GPProfile profile;
    /* 004 */ char nick [31];
    /* 023 */ char uniquenick [21];
    /* 038 */ char firstname [31];
    /* 057 */ char lastname [31];
    /* 076 */ char email [51];
};

struct GPRecvBuddyAuthArg {
    /* 000 */ GPProfile profile;
    /* 004 */ u32 date;
};

struct GPRecvBuddyMessageArg {
    /* 000 */ GPProfile profile;
    /* 004 */ u32 date;
    /* 008 */ char *message;
};

struct GPRecvBuddyRequestArg {
    /* 000 */ GPProfile profile;
    /* 004 */ u32 date;
    /* 008 */ char reason [1025];
};

struct GPRecvBuddyRevokeArg {
    /* 000 */ GPProfile profile;
    /* 004 */ u32 date;
};

struct GPRecvBuddyStatusArg {
    /* 000 */ GPProfile profile;
    /* 004 */ u32 date;
    /* 008 */ int index;
};

struct GPRegisterCdKeyResponseArg {
    /* 000 */ GPResult result;
};

struct GPRegisterUniqueNickResponseArg {
    /* 000 */ GPResult result;
};

struct GPSuggestUniqueNickResponseArg {
    /* 000 */ GPResult result;
    /* 004 */ int numSuggestedNicks;
    /* 008 */ char **suggestedNicks;
};

struct GPUniqueMatch {
    /* 000 */ GPProfile profile;
    /* 004 */ char uniqueNick [21];
};

struct UnkNode_020a99f8 {
    u8 pad0[0xc];
    struct UnkNode_020a99f8 *next;
};

struct UnkList_020a9a44 {
    u8 pad0[0x40];
    GTI2Socket *head;
    GTI2Socket *first;
    GTI2Socket *last;
};

struct Ver_020a97a0 {
    u32 a;
    u32 b;
    u32 c;
};

struct GP_020a911c {
    u8 pad0[0x1c0];
    GPICallback cbs[2];     /* 0x1c0 */
};

struct Conn_020a8d0c {
    u8 pad0[0x110];
    char nick[0x90];            /* 0x110 */
    s32 f1a0;                   /* 0x1a0 */
    u8 pad1a4[0x5d4 - 0x1a4];
    GPIPeer *ops;           /* 0x5d4 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern char data_02110cc0[];
extern char data_02110cec[];
extern char data_02110d08[];
extern char data_02110d10[];
extern char data_02110d18[];
extern char data_02110d20[];
extern char data_02110d28[];
extern char data_02110d30[];
extern char data_02110d38[];
extern char data_02110d5c[];
extern char data_02110d64[];
extern char data_02110d84[];
extern char data_02110d8c[];
extern char data_02110d9c[];
extern char data_02110da0[];
extern char data_02110dbc[];
extern char data_02110de0[];
extern char data_02110dfc[];
extern char data_02110e34[];
extern char data_02110e38[];
extern char data_02110e40[];
extern char data_02110e48[];
extern char data_02110e5c[];
extern char data_02110e60[];
extern char data_02110e70[];
extern char data_02110e98[];
extern char data_02110ee0[];
extern char data_02110f2c[];
extern char data_02110f54[];
extern char data_02110f80[];
extern char data_02110fac[];
extern char data_02110fc8[];
extern char data_02110fe0[];
extern char data_02110ffc[];
extern char data_02111028[];

s32 gpiProcessPeerInitiatingConnection(Conn_020a8d0c **conn, GPIPeer *op);
int gpiProcessPeerAcceptingConnection(u8 **p, GPIPeer *c);
int gpiPeerSendMessages(void *p, GPIPeer *c);
int gpiProcessPeerConnected(GP_020a911c **p, GPIPeer *c);
void gpiCheckTimedOutPeerOperations(void *p, GPIPeer *c);
int gpiProcessPeer(void *p, GPIPeer *r);
void gpiDestroyPeer(s32 p0, u8 *p1);
void gpiRemovePeer(u8 **p, GPIPeer *conn);
int gpiProcessPeers(u8 **p);
GPIPeer *gpiGetPeerByProfile(u8 **p, u32 id);
GPIPeer *gpiGetPeerByAddr(u8 **p, u32 sock, u16 port);
void gpiFreeMessage(u8 *p0);
GPIPeer *gpiAddPeer(u8 **p, u32 id, u32 a2);
int gpiPeerGetSig(void *p, GPIPeer *c);
int gpiPeerStartConnect(u8 **p, GPIPeer *c);
int gpiPeerAddMessage(u8 **p, GPIPeer *c, u32 type, const char *s);
int gpiPeerStartTransferMessage(void *p, void *c, int a2, Ver_020a97a0 *v);
int gpiPeerFinishTransferMessage(void *p, GPIPeer *c, const char *data, s32 len);
void gpiPeerLeftCallback(u32 sock, u16 port, int a2, void *p);
void gpiPeerMessageCallback(u32 ip, u16 port, const char *data, s32 len, s32 unused, void *arg);
void gpiPeerAcceptedCallback(u32 sock, u16 port, int a2, BOOL close, void *p);
void gpiPeerPingReplyCallback(void);
void gpiPeerAddOp(GPIPeer *l, UnkNode_020a99f8 *n);
void gpiPeerRemoveOp(UnkList_020a9a44 *l, GTI2Socket *n);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GP_GPIPEER_H */
