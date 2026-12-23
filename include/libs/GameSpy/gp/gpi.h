#ifndef LIBS_GAMESPY_GP_GPI_H
#define LIBS_GAMESPY_GP_GPI_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/common/hashtable.h"
#include "libs/GameSpy/gp/gpiBuffer.h"
#include "libs/GameSpy/gp/gpiCallback.h"
#include "libs/GameSpy/gp/gpiConnect.h"
#include "libs/GameSpy/gp/types.h"
#include "libs/GameSpy/types.h"

typedef struct GPIBuffer GPIBuffer;
typedef struct GPICallback GPICallback;
typedef struct GPICallbackData GPICallbackData;
typedef struct GPIConnection GPIConnection;
typedef struct GPIOperation GPIOperation;
typedef struct GPIPeer GPIPeer;
typedef struct GPIProfileList GPIProfileList;
typedef struct UnkBuf2_020a3a3c UnkBuf2_020a3a3c;
typedef struct UnkBuf_020a3a3c UnkBuf_020a3a3c;
typedef struct UnkStruct_020a3a3c UnkStruct_020a3a3c;
typedef struct W97Conn_gpiProcessConnectionManager W97Conn_gpiProcessConnectionManager;

struct GPIProfileList {
    /* 000 */ HashTable profileTable;  /* 4 buckets */
    /* 004 */ int num;  /* profiles in the table (never lowered) */
    /* 008 */ int numBuddies;  /* also the next buddyIndex */
};

struct GPIConnection {
    /* 000 */ char errorString [256];
    /* 100 */ GPIBool infoCaching;  /* set to 1 */
    /* 104 */ GPIBool infoCachingBuddyOnly;
    /* 108 */ GPIBool simulation;  /* public calls then return empty results */
    /* 10c */ GPEnum firewall;  /* gpiConnect always sets 1 */
    /* 110 */ char nick [31];
    /* 12f */ char uniquenick [21];
    /* 144 */ char email [51];  /* lower case */
    /* 177 */ char password [31];
    /* 196 */ u8 pad_196[0x2];
    /* 198 */ int sessKey;  /* from \lc\2 */
    /* 19c */ int userid;
    /* 1a0 */ int profileid;
    /* 1a4 */ int partnerID;
    /* 1a8 */ GPICallback callbacks[9];  /* GPICallbackSlot */
    /* 1f0 */ SOCKET cmSocket;  /* connection manager */
    /* 1f4 */ int connectState;  /* GPIConnectState */
    /* 1f8 */ GPIBuffer socketBuffer;  /* raw input */
    /* 208 */ char *inputBuffer;  /* one command */
    /* 20c */ int inputBufferSize;
    /* 210 */ GPIBuffer outputBuffer;
    /* 220 */ char mHeader [16];  /* "gamespygp", header of the peer UDP packets */
    /* 230 */ u16 peerPort;  /* 0 behind a firewall; sent as \port\ */
    /* 232 */ u8 pad_232[0x2];
    /* 234 */ int nextOperationID;  /* starts at 2 */
    /* 238 */ int numSearches;
    /* 23c */ GPEnum lastStatusState;  /* 23c -1 after reset */
    /* 240 */ u8 unk_240[0x3b4 - 0x240];  /* own new style status (ip, ports, strings); not read here */
    /* 3b4 */ DArray extendedInfoKeys;  /* own GPIKey elements */
    /* 3b8 */ char lastStatusString [256];
    /* 4b8 */ char lastLocationString [256];
    /* 5b8 */ GPErrorCode errorCode;
    /* 5bc */ GPIBool fatalError;  /* gpiProcess then disconnects and resets */
    /* 5c0 */ void *diskCache;  /* set to 0, never used here */
    /* 5c4 */ GPIOperation *operationList;
    /* 5c8 */ GPIProfileList profileList;
    /* 5d4 */ GPIPeer *peerList;
    /* 5d8 */ GPICallbackData *callbackList;
    /* 5dc */ GPICallbackData *lastCallback;
    /* 5e0 */ GPIBuffer updateproBuffer;  /* pending \updatepro\ fields */
    /* 5f0 */ GPIBuffer updateuiBuffer;  /* pending \updateui\ fields */
    /* 600 */ u8 unk_600[8];  /* not used here */
    /* 608 */ int productID;
    /* 60c */ int namespaceID;
    /* 610 */ char loginTicket [25];  /* \lt\ */
    /* 629 */ u8 pad_629[0x3];
    /* 62c */ GPEnum quietModeFlags;  /* sent as \quiet\ */
    /* 630 */ u32 kaTransmit;  /* time of the last traffic, ms */
};

/* connection object: *(W97Conn **)conn */
struct W97Conn_gpiProcessConnectionManager {
    u8 pad0[0x1f0];
    s32 sock;           /* 0x1f0 */
    s32 connectState;   /* 0x1f4 */
    GPIBuffer sockBuf;     /* 0x1f8 */
    char *input;        /* 0x208 */
    s32 inputSize;      /* 0x20c */
    GPIBuffer outBuf;      /* 0x210 */
    u8 pad220[0x610 - 0x220];
    char ticket[0x20];  /* 0x610 */
    u32 kaTime;         /* 0x630 */
};

struct UnkBuf_020a3a3c {
    void *data;         /* 0x0 */
    s32 pos;            /* 0x4 */
    s32 len;            /* 0x8 */
    s32 cap;            /* 0xc */
};

struct UnkBuf2_020a3a3c {
    void *data;         /* 0x0 */
    s32 len;            /* 0x4 */
};

struct UnkStruct_020a3a3c {
    u8 pad0[0x110];
    char s110[0x1f];    /* 0x110 */
    char s12F[0x15];    /* 0x12f */
    char s144[0x54];    /* 0x144 */
    s32 unk198;         /* 0x198 */
    s32 unk19C;         /* 0x19c */
    s32 unk1A0;         /* 0x1a0 */
    u8 pad1A4[0x1f0 - 0x1a4];
    s32 unk1F0;         /* 0x1f0 */
    s32 unk1F4;         /* 0x1f4 */
    UnkBuf_020a3a3c b1F8;   /* 0x1f8 */
    UnkBuf2_020a3a3c b208;  /* 0x208 */
    UnkBuf_020a3a3c b210;   /* 0x210 */
    u8 pad220[0x234 - 0x220];
    s32 unk234;         /* 0x234 */
    s32 unk238;         /* 0x238 */
    s32 unk23C;         /* 0x23c */
    u8 pad240[0x3b8 - 0x240];
    char name[0x100];   /* 0x3b8 */
    char pass[0x100];   /* 0x4b8 */
    u8 pad5B8[4];
    s32 unk5BC;         /* 0x5bc */
    u8 pad5C0[4];
    void *reqs;        /* 0x5c4 */
    u8 pad5C8[0x5d0 - 0x5c8];
    s32 unk5D0;         /* 0x5d0 */
    s32 unk5D4;         /* 0x5d4 */
    u8 pad5D8[0x5e0 - 0x5d8];
    UnkBuf_020a3a3c b5E0;   /* 0x5e0 */
    UnkBuf_020a3a3c b5F0;   /* 0x5f0 */
    u8 pad600[0x630 - 0x600];
    s32 unk630;         /* 0x630 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern char data_02110064[];
extern char data_02110068[];
extern char data_02110094[];
extern char data_0211009c[];
extern char data_021100a8[];
extern char data_021100b8[];
extern char data_021100c0[];
extern char data_021100e8[];
extern char data_021100f0[];
extern char data_021100f8[];
extern char data_02110100[];
extern char data_02110108[];
extern char data_0211012c[];
extern char data_02110154[];

int gpiInitialize(GPIConnection **out, s32 a1, s32 a2, s32 a3);
void gpiDestroy(u8 *p0);
s32 gpiResetProfile(s32 p0, u8 *p1);
s32 gpiReset(UnkStruct_020a3a3c **conn);
s32 gpiProcessConnectionManager(W97Conn_gpiProcessConnectionManager **conn);
int gpiProcess(u8 **p, BOOL block);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GP_GPI_H */
