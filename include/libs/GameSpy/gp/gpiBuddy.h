#ifndef LIBS_GAMESPY_GP_GPIBUDDY_H
#define LIBS_GAMESPY_GP_GPIBUDDY_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/gp/types.h"

typedef struct GPIBuddyStatus GPIBuddyStatus;
typedef struct GPIBuddyStatusInfo GPIBuddyStatusInfo;
typedef struct GPIPeer GPIPeer;
typedef struct GPIProfile GPIProfile;
typedef struct GPRecvGameInviteArg GPRecvGameInviteArg;
typedef struct Item_020a5594 Item_020a5594;
typedef struct W97Buf W97Buf;
typedef struct W97Conn_gpiBuddyHandleKeyReply W97Conn_gpiBuddyHandleKeyReply;
typedef struct W97Conn_gpiProcessRecvBuddyMessage W97Conn_gpiProcessRecvBuddyMessage;
typedef struct W97Conn_gpiProcessRecvBuddyStatusInfo W97Conn_gpiProcessRecvBuddyStatusInfo;

struct GPIBuddyStatus {
    /* 000 */ s32 buddyIndex;
    /* 004 */ s32 status;
    /* 008 */ char *statusString;  /* may be NULL */
    /* 00c */ char *locationString;  /* may be NULL */
    /* 010 */ u32 ip;
    /* 014 */ u16 port;
    /* 016 */ u8 pad_16[2];
    /* 018 */ s32 quietModeFlags;
};

struct GPIBuddyStatusInfo {
    /* 000 */ int buddyIndex;
    /* 004 */ GPEnum statusState;  /* \state\ */
    /* 008 */ char *richStatus;  /* \rstatus\ */
    /* 00c */ char *gameType;  /* \gameType\ */
    /* 010 */ char *gameVariant;  /* \gameVnt\ */
    /* 014 */ char *gameMapName;  /* \gameMn\ */
    /* 018 */ int sessionFlags;  /* \sessflags\ */
    /* 01c */ u32 buddyIp;  /* \bip\, network order */
    /* 020 */ u16 buddyPort;  /* \bport\; 0 = no direct link possible */
    /* 022 */ u8 pad_22[0x2];
    /* 024 */ u32 hostIp;  /* \hostip\ */
    /* 028 */ u32 hostPrivateIp;  /* \hprivip\ */
    /* 02c */ u16 queryPort;  /* \qport\ */
    /* 02e */ u16 hostPort;  /* \hport\ */
    /* 030 */ GPEnum quietModeFlags;  /* \qmodeflags\ */
    /* 034 */ int productId;  /* \product\ */
    /* 038 */ DArray extendedInfoKeys;  /* GPIKey elements, from keys replies */
};

struct GPRecvGameInviteArg {
    /* 000 */ GPProfile profile;
    /* 004 */ int productID;
    /* 008 */ char location [256];
};

struct W97Buf {
    char *buffer;   /* 0x00 */
    s32 size;       /* 0x04 */
    s32 len;        /* 0x08 */
    s32 pos;        /* 0x0c */
};

/* connection object: *(W97Conn **)conn */
struct W97Conn_gpiBuddyHandleKeyReply {
    u8 pad0[0x1f0];
    s32 sock;           /* 0x1f0 */
    s32 connectState;   /* 0x1f4 */
    W97Buf sockBuf;     /* 0x1f8 */
    char *input;        /* 0x208 */
    s32 inputSize;      /* 0x20c */
    W97Buf outBuf;      /* 0x210 */
    u8 pad220[0x610 - 0x220];
    char ticket[0x20];  /* 0x610 */
    u32 kaTime;         /* 0x630 */
};

struct Item_020a5594 {
    u8 pad[8];
    s32 *a;
    s32 *b;
};

/* connection object: *(W97Conn **)conn */
struct W97Conn_gpiProcessRecvBuddyMessage {
    u8 pad0[0x1f0];
    s32 sock;           /* 0x1f0 */
    s32 connectState;   /* 0x1f4 */
    W97Buf sockBuf;     /* 0x1f8 */
    char *input;        /* 0x208 */
    s32 inputSize;      /* 0x20c */
    W97Buf outBuf;      /* 0x210 */
    u8 pad220[0x610 - 0x220];
    char ticket[0x20];  /* 0x610 */
    u32 kaTime;         /* 0x630 */
};

/* connection object: *(W97Conn **)conn */
struct W97Conn_gpiProcessRecvBuddyStatusInfo {
    u8 pad0[0x1f0];
    s32 sock;           /* 0x1f0 */
    s32 connectState;   /* 0x1f4 */
    W97Buf sockBuf;     /* 0x1f8 */
    char *input;        /* 0x208 */
    s32 inputSize;      /* 0x20c */
    W97Buf outBuf;      /* 0x210 */
    u8 pad220[0x610 - 0x220];
    char ticket[0x20];  /* 0x610 */
    u32 kaTime;         /* 0x630 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern char data_02110160[];
extern char data_0211016c[];
extern char data_02110178[];
extern char data_02110188[];
extern char data_02110190[];
extern char data_02110198[];
extern char data_021101a0[];
extern char data_021101d0[];
extern char data_021101d4[];
extern char data_021101dc[];
extern char data_021101ec[];
extern char data_021101f4[];
extern char data_02110200[];
extern char data_02110204[];
extern char data_0211020c[];
extern char data_02110214[];
extern char data_0211021c[];
extern char data_02110220[];
extern char data_02110228[];
extern char data_0211022c[];
extern char data_02110230[];
extern char data_0211023c[];
extern char data_02110244[];
extern char data_0211024c[];
extern char data_02110254[];
extern char data_02110260[];
extern char data_0211026c[];
extern char data_02110274[];
extern char data_0211027c[];
extern char data_02110288[];
extern char data_02110294[];
extern char data_021102a0[];
extern char data_021102ac[];
extern char data_021102b8[];
extern char data_021102c4[];
extern char data_021102d4[];
extern char data_021102d8[];
extern char data_021102dc[];
extern char data_021102f0[];
extern char data_021102f8[];
extern char data_0211031c[];
extern char data_02110328[];

int gpiSendAuthBuddyRequest(u8 **p, GPIProfile *info);
s32 gpiProcessRecvBuddyMessage(W97Conn_gpiProcessRecvBuddyMessage **conn, char *in);
s32 gpiProcessRecvBuddyStatusInfo(W97Conn_gpiProcessRecvBuddyStatusInfo **conn, const char *cmd);
int gpiSendServerBuddyMessage(u8 **p, u32 a1, u32 a2, const char *a3);
int gpiSendBuddyMessage(u8 **p, u32 a1, s32 a2, u32 a3, s32 a4, s32 a5);
int gpiBuddyHandleKeyRequest(void *p, GPIPeer *a1);
s32 gpiBuddyHandleKeyReply(W97Conn_gpiBuddyHandleKeyReply **conn, GPIPeer *peer, char *data);
int gpiAuthBuddyRequest(u8 **p, int a1);
BOOL gpiFixBuddyIndices(void *p, Item_020a5594 *it, s32 lim);
int gpiDeleteBuddy(u8 **p, u32 a1, s32 mode);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GP_GPIBUDDY_H */
