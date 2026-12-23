#ifndef LIBS_DWC_RAKURAKU_RAKURAKU_H
#define LIBS_DWC_RAKURAKU_RAKURAKU_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/os/os_mutex.h"
#include "libs/NitroSDK/os/os_thread.h"

typedef struct AossApConfig AossApConfig;
typedef struct AossRate AossRate;
typedef struct AossWcm AossWcm;
typedef struct Bytes7 Bytes7;
typedef struct Id8_0207a198 Id8_0207a198;
typedef struct MD5_CTX MD5_CTX;
typedef struct OSMutex OSMutex;
typedef struct OSThread OSThread;
typedef struct RakuRaku RakuRaku;
typedef struct RakuRakuConfig RakuRakuConfig;
typedef struct RakuRakuMessage RakuRakuMessage;
typedef struct RakuRakuPacket RakuRakuPacket;
typedef struct RakuRakuReceived RakuRakuReceived;
typedef struct RakuRakuRecord RakuRakuRecord;
typedef struct RakuRakuScan RakuRakuScan;
typedef struct RakuRakuScanEntry RakuRakuScanEntry;
typedef struct RakuRakuSessionKey RakuRakuSessionKey;
typedef struct RakuRakuSharedKey RakuRakuSharedKey;
typedef struct RakuRakuStatus RakuRakuStatus;
typedef struct RakurakuResult RakurakuResult;
typedef struct SOCSockAddrIn SOCSockAddrIn;
typedef struct Tag_02079c8c Tag_02079c8c;
typedef struct UnkStruct_02078370 UnkStruct_02078370;
typedef struct UnkStruct_0207a010_Blk UnkStruct_0207a010_Blk;
typedef struct UnkStruct_0211ecf0_RakuRaku_Start UnkStruct_0211ecf0_RakuRaku_Start;
typedef struct UnkStruct_0211ee5c UnkStruct_0211ee5c;
typedef struct UnkStruct_0211ef44_0207a198 UnkStruct_0211ef44_0207a198;
typedef struct UnkStruct_0211f030_0207a198 UnkStruct_0211f030_0207a198;
typedef struct UnkStruct_0211f044 UnkStruct_0211f044;
typedef struct UnkStruct_0211f070_RakuRaku_ParseSettings UnkStruct_0211f070_RakuRaku_ParseSettings;
typedef struct UnkStruct_0211f140 UnkStruct_0211f140;
typedef struct W25WmBuf W25WmBuf;
typedef struct WCMConfig WCMConfig;
typedef struct WCMWepDesc WCMWepDesc;
typedef struct WMBssDesc WMBssDesc;
typedef struct gsLargeInt_t gsLargeInt_t;

#define RATE_BASIC 0x80                   /* or-ed to a rate of the basic rate set */
#define RAKURAKU_PORT 58881               /* e601; stored as 01e6 = already swapped */

typedef enum WcmWrapperState {
    WCM_STATE_NONE = 0,
    WCM_STATE_INITIALIZED = 1,
    WCM_STATE_CLEANING_UP = 2,
    WCM_STATE_IDLE = 3,
    WCM_STATE_GOING_IDLE = 4,
    WCM_STATE_SEARCHING = 5,
    WCM_STATE_SEARCH_REQUESTED = 6,
    WCM_STATE_CONNECTED = 7,
    WCM_STATE_CONNECT_REQUESTED = 8
} WcmWrapperState;

typedef enum WcmMessage {
    WCM_MSG_UNKNOWN_NOTIFY = 1,
    WCM_MSG_ERROR = 2,
    WCM_MSG_WCM_LOST = 3,
    WCM_MSG_SCAN_ROUND = 4,
    WCM_MSG_FOUND_AP = 5,
    WCM_MSG_STARTED = 6,
    WCM_MSG_SEARCH_STARTED = 8,
    WCM_MSG_SEARCH_FAILED = 9,
    WCM_MSG_SEARCH_ENDED = 10,
    WCM_MSG_SEARCH_END_FAILED = 11,
    WCM_MSG_CONNECTED = 12,
    WCM_MSG_CONNECT_FAILED = 13,
    WCM_MSG_DISCONNECTED = 14,
    WCM_MSG_DISCONNECT_FAILED = 15,
    WCM_MSG_CONNECT_ALARM = 18,
    WCM_MSG_SCAN_ALARM = 19,
    WCM_MSG_CLEANED_UP = 20
} WcmMessage;

typedef enum RakuRakuStep {
    RR_STEP_FIND_AP = 1,
    RR_STEP_CONNECT = 2,
    RR_STEP_OPEN_SOCKET = 3,
    RR_STEP_WAIT_HELLO = 4,
    RR_STEP_SEND_HELLO = 5,
    RR_STEP_WAIT_KEY = 6,
    RR_STEP_SEND_KEY = 7,
    RR_STEP_WAIT_SETTINGS = 8,
    RR_STEP_SEND_ACK = 9,
    RR_STEP_FINISH = 10
} RakuRakuStep;

typedef enum RakuRakuStatusCode {
    RR_STATUS_STARTED = 1,
    RR_STATUS_SCANNING = 2,
    RR_STATUS_AP_FOUND = 3,
    RR_STATUS_HELLO_RECEIVED = 4,
    RR_STATUS_KEY_RECEIVED = 5,
    RR_STATUS_DONE = 6,
    RR_STATUS_STOPPED = 7
} RakuRakuStatusCode;

typedef enum RakuRakuResult {
    RR_OK = 1,
    RR_ERROR_MEMORY = -1,
    RR_ERROR_WIRELESS = -2,
    RR_ERROR_NO_AP = -3,
    RR_ERROR_SEND_OR_NO_KEY = -4,
    RR_ERROR_INITIAL = -5,
    RR_ERROR_TOO_MANY_APS = -6,
    RR_ERROR_BAD_SETTINGS = -7,
    RR_ERROR_CANCELLED = -8,
    RR_ERROR_NO_THREAD = -9,
    RR_ERROR_WRONG_STATE = -10
} RakuRakuResult;

typedef enum RakuRakuPacketType {
    RR_PACKET_HELLO = 1,
    RR_PACKET_HELLO_REPLY = 2,
    RR_PACKET_AP_KEY = 3,
    RR_PACKET_CLIENT_KEY = 4,
    RR_PACKET_SETTINGS = 5,
    RR_PACKET_ACK = 6
} RakuRakuPacketType;

typedef enum RakuRakuRecordType {
    RR_REC_VERSION_1 = 1,
    RR_REC_VERSION_2 = 2,
    RR_REC_SECURITY_TYPES = 3,
    RR_REC_OWN_MAC = 4,
    RR_REC_WANTS_MAC = 5,
    RR_REC_AP_KEY = 257,
    RR_REC_CLIENT_KEY = 258,
    RR_REC_SSID = 513,
    RR_REC_SECURITY_MODE = 514,
    RR_REC_KEY_FORMAT = 515,
    RR_REC_204 = 516,
    RR_REC_KEY_INDEX = 517,
    RR_REC_KEY_0 = 518,
    RR_REC_WPA_KEY = 522,
    RR_REC_ACK = 769
} RakuRakuRecordType;

struct AossApConfig {
    /* 000 */ u32 ssidLength;
    /* 004 */ u8 ssid[0x20];
    /* 024 */ u32 authentication;  /* 0 open, 1 shared key */
    /* 028 */ u32 keyLength;  /* 5, 13 or 16 */
    /* 02c */ u8 key[0x10];
};

struct AossRate {
    /* 000 */ u16 mask;
    /* 002 */ u8 rate;
    /* 003 */ u8 pad_3;
};

struct AossWcm {
    /* 000 */ void *wcmWork;  /* 2300 bytes */
    /* 004 */ u32 searchOption;
    /* 008 */ WCMConfig *config;
    /* 00c */ u32 connectOption;
    /* 010 */ const u8 *bssid;  /* sAossBssid or the any-BSSID constant 020fe0ec */
    /* 014 */ const u8 *ssid;  /* sAossSsid or the any-SSID constant 020fe0f4 */
    /* 018 */ u32 state;  /* WcmWrapperState */
    /* 01c */ void (*callback)(s32 message, s32 arg);  /* arg is always 0 */
    /* 020 */ WMBssDesc *bssDesc;
    /* 024 */ WCMWepDesc *wepDesc;
};

struct MD5_CTX {
    /* 000 */ u32 state[4];
    /* 010 */ u32 count[2];  /* length in bits, low word first */
    /* 018 */ u8 buffer[64];
};

struct RakuRaku {
    /* 000 */ u8 ackValue;  /* data of record 301 */
    /* 001 */ u8 pad_1[3];
    /* 004 */ void *(*alloc)(u32 size);
    /* 008 */ WCMConfig *wcmConfig;
    /* 00c */ void (*free)(void *p);
    /* 010 */ s32 isCancelled;  /* set by RakuRaku_Stop, ends all loops */
    /* 014 */ s32 packetLength;
    /* 018 */ s32 apIndex;  /* index into apList */
    /* 01c */ s32 step;  /* RakuRakuStep */
    /* 020 */ s32 isConnected;  /* WCM connection exists */
    /* 024 */ s32 isSocketStarted;
    /* 028 */ WCMWepDesc *wepDesc;  /* 60 bytes */
    /* 02c */ s32 wcmState;  /* WcmWrapperState */
    /* 030 */ void *threadStack;
    /* 034 */ s32 messageLength;
    /* 038 */ s32 status;  /* RakuRakuStatusCode */
    /* 03c */ void *wcmWork;  /* 2300 bytes */
    /* 040 */ void *wcmBuffer;  /* wirelessMemory rounded up to 20 */
    /* 044 */ const u8 *searchBssid;
    /* 048 */ const u8 *searchSsid;
    /* 04c */ WMBssDesc *bssDesc;  /* access point to connect to */
    /* 050 */ s32 wantsMac;  /* set by RakuRaku_ParseHello (symbol data_0211ed40) */
    /* 054 */ void *wirelessMemory;  /* maxAccessPoints * 190 + 24d0 bytes */
    /* 058 */ u32 connectOption;
    /* 05c */ WMBssDesc *apList;  /* maxAccessPoints entries */
    /* 060 */ u32 searchOption;
    /* 064 */ s32 isThreadCreated;
    /* 068 */ s32 messageWriteIndex;
    /* 06c */ s32 messageReadIndex;
    /* 070 */ s32 maxAccessPoints;
    /* 074 */ s32 isWirelessStarted;
    /* 078 */ s32 result;  /* RakuRakuResult */
    /* 07c */ void (*statusCallback)(const RakuRakuStatus *);
    /* 080 */ void (*wcmCallback)(s32 message, s32 arg);  /* sRakuRakuWcmCallback */
    /* 084 */ s32 messages[4];  /* sRakuRakuMessages; 0 = empty */
    /* 094 */ OSMutex mutex;  /* size 18, sRakuRakuMutex; no init call exists */
    /* 0ac */ OSThread thread;  /* size c0, sRakuRakuThread */
};

struct RakuRakuConfig {
    /* 000 */ u8 *recordArea;  /* 0211f22c = sRakuRakuMessage + 8 */
    /* 004 */ s32 isDebug;  /* 1; guards two MAC to text conversions whose result is not used (tentative) */
    /* 008 */ u32 stackSize;  /* 800 */
    /* 00c */ u32 deadline;  /* 1 = none, else time in ms (RakuRaku_GetTimeMs) */
    /* 010 */ u32 maxAccessPoints;  /* 40 */
};

struct RakuRakuMessage {
    /* 000 */ u16 length;
    /* 002 */ u8 zero[6];
    /* 008 */ u8 records[1];
};

struct RakuRakuPacket {
    /* 000 */ u16 type;
    /* 002 */ u16 length;  /* of body, with the 8 extra bytes of a wrapped body */
    /* 004 */ u16 zero;
    /* 006 */ u8 body[1];  /* message; then u16 byte sum of everything before it */
};

struct RakuRakuReceived {
    /* 000 */ u8 unk_0[0x100];
    /* 100 */ char ssid [0x20];  /* record 201 */
    /* 120 */ u8 unk_120[0xc];
    /* 12c */ u32 securityMode;  /* record 202: 0 none, 1 WEP, 2 and 3 WPA types */
    /* 130 */ u32 keyIndex;  /* record 205: 0 is an error for WEP */
    /* 134 */ u8 unk_134[0x28];
    /* 15c */ struct { u32 format; u32 unk_4; char key[0x20]; } wep[4];
    /* 1fc */ u8 wpaKey[0x48];  /* record 20a */
    /* 244 */ u8 unk_244[0x10];
};

struct RakuRakuRecord {
    /* 000 */ u16 type;
    /* 002 */ u16 length;
    /* 004 */ u8 data[1];
};

struct RakuRakuScanEntry {
    /* 000 */ u32 ssidLength;
    /* 004 */ u8 ssid[0x24];  /* zero-terminated */
    /* 028 */ u8 bssid[6];
    /* 02e */ u16 isEncrypted;  /* capaInfo & 10 */
};

struct RakuRakuScan {
    /* 000 */ u32 count;
    /* 004 */ RakuRakuScanEntry entries[1];
};

struct RakuRakuSessionKey {
    /* 000 */ u8 fromAp[8];
    /* 008 */ u8 fromClient[0x10];
};

struct RakuRakuSharedKey {
    /* 000 */ u8 higherMac[6];
    /* 006 */ u8 lowerMac[6];
    /* 00c */ u8 tag[4];
};

struct RakuRakuStatus {
    /* 000 */ s32 status;
    /* 004 */ s32 remainingMs;
    /* 008 */ s32 result;
};

struct RakurakuResult {
    /* 000 */ u8 ssid[0x20];
    /* 020 */ s32 wepMode;  /* 1, 2, 3 = DWCUtilWepMode, else none */
    /* 024 */ u8 unk_24[4];
    /* 028 */ u8 wepKey[4][0x20];
    /* 0a8 */ u8 unk_a8[0x40];
};

struct W25WmBuf {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
};

struct UnkStruct_0207a010_Blk { u32 w[16]; };

struct Bytes7 { u8 b[7]; };

struct Tag_02079c8c {
    u8 b[4];
};

struct UnkStruct_0211f044 {
    u32 w[8];
};

struct UnkStruct_0211f140 {
    u32 w[0x12];
};

struct UnkStruct_0211f070_RakuRaku_ParseSettings {
    u32 f0;
    u32 f4;
    u8 pad8[0x28];
    u32 f30;
};

struct Id8_0207a198 {
    u8 b[8];
};

struct UnkStruct_0211ef44_0207a198 {
    u32 w[0x95];
};

struct UnkStruct_0211f030_0207a198 {
    u8 pad0[0x14];
    s8 f14;
};

struct UnkStruct_0211ecf0_RakuRaku_Start {
    u8 pad0[4];
    void *(*alloc)(u32 size);
    u8 pad8[4];
    u32 xc;
    u32 x10;
    u8 pad14[0x30 - 0x14];
    void *x30;
    u8 pad34[4];
    s32 x38;
    u8 pad3c[0x64 - 0x3c];
    s32 x64;
    u8 pad68[0x74 - 0x68];
    s32 x74;
    s32 x78;
    u32 x7c;
};

struct UnkStruct_0211ee5c { u32 w[0xe8 / 4]; };

#ifdef __cplusplus
extern "C" {
#endif

extern Bytes7 kRakuRakuSecurityTypes;
extern const u32 rcon[];
extern const u32 Td2[256];
extern const u32 Td3[256];
extern const u32 Td4[256];
extern const u32 Te0[256];
extern const u32 Te1[256];
extern const u32 Te2[256];
extern const u32 Te3[256];
extern const u32 Te4[256];
extern const u32 Td0[256];
extern const u32 Td1[256];
extern RakuRakuConfig sRakuRakuConfig;
extern u8 sRakuRakuSocketConfig[];
extern char data_0210d580[];
extern u8 PADDING_rakuraku[];
extern const Tag_02079c8c data_0210d5d4;
extern UnkStruct_0211ecf0_RakuRaku_Start sRakuRaku;
extern u8 data_0211ed40[];
extern void (*sRakuRakuWcmCallback)(s32, s32);
extern u8 sRakuRakuMessages[];
extern u8 sRakuRakuMutex[];
extern u8 sRakuRakuThread[];
extern UnkStruct_0211ee5c sRakuRakuSettings;
extern RakuRakuConfig data_0211ee70;
extern u8 data_0211ee84[];
extern UnkStruct_0207a010_Blk data_0211ef04;
extern UnkStruct_0211ef44_0207a198 sRakuRakuReceived;
extern UnkStruct_0211f030_0207a198 data_0211f030;
extern UnkStruct_0211f044 data_0211f044;
extern UnkStruct_0211f070_RakuRaku_ParseSettings data_0211f070;
extern u8 data_0211f0a8[];
extern UnkStruct_0211f140 data_0211f140;
extern u8 sRakuRakuOwnMac[];
extern u8 sRakuRakuApBssid[];
extern u8 sRakuRakuBssid[];
extern RakuRakuSharedKey sRakuRakuSharedKey;
extern Id8_0207a198 sRakuRakuSessionKey;
extern u8 data_0211f1c8[];
extern u8 sRakuRakuSsid[];
extern u8 sRakuRakuApSsid[];
extern u8 sRakuRakuMessage[];
extern u8 sRakuRakuPacket[];

void *__memcpy(void *, const void *, unsigned long);
void RakuRaku_WcmNotify(UnkStruct_02078370 *arg);
BOOL RakuRaku_WcmReturnToIdle(void);
s32 RakuRaku_WcmCopyApList(u8 *buf, s32 max);
BOOL RakuRaku_WcmSearch(u8 *bssid, u8 *ssid, s32 len, u32 d);
s32 RakuRaku_WcmDisconnect(void);
s32 RakuRaku_WcmCleanup(void);
BOOL RakuRaku_WcmConnect(const void *cfg, const void *opt, u32 arg);
BOOL RakuRaku_WcmStartup(void *cb, u8 *buf, u32 size);
s32 RakuRaku_GetWcmState(void);
s32 RakuRaku_SocketAlloc(s32 p0, s32 p1);
void RakuRaku_SocketFree(s32 p0, s32 p1, s32 p2);
void RakuRaku_ClearMessages(void);
s32 RakuRaku_PopMessage(void);
void RakuRaku_PushMessage(s32 p0);
void RakuRaku_OnAlarm(s32 p0);
s32 RakuRaku_StartWireless(u32 idx);
BOOL RakuRaku_StopWireless(void);
s32 RakuRaku_ConnectToAp(void);
void RakuRaku_DisconnectFromAp(void);
BOOL RakuRaku_FindReadyAp(gsLargeInt_t *a, gsLargeInt_t *b, u32 *out);
s32 RakuRaku_WaitForReadyAp(void);
s32 RakuRaku_SendTo(void *s, const SOCSockAddrIn *sa, s32 unused, const void *buf, s32 len);
void RakuRaku_Broadcast(void *a, void *b, void *c);
void RakuRaku_SendPacket(s32 p0, s32 p1, s32 p2, s32 p3);
u8 *RakuRaku_ParsePacket(u8 *p, u32 *a, u32 *n);
u8 *RakuRaku_NextRecord(u8 **pp, u8 *limit, u32 *a, u32 *n);
void RakuRaku_GetFirstRecord(u16 *p, void *a, void *b);
s32 RakuRaku_MakePacket(u8 *pkt, s32 cmd, u8 *hdr, s32 len, s32 key);
u8 *RakuRaku_WriteRecord(u8 *p, int tag, const void *src, u32 n);
s32 RakuRaku_MakeMessage(u8 *p0);
BOOL RakuRaku_ParseHello(u8 *pkt, BOOL *out);
u32 RakuRaku_DecodePacket(void *ctx, int want, void *dst, void *key);
void RakuRaku_MakeHelloReply(void *arg);
s32 RakuRaku_GetMacAddress(void);
BOOL RakuRaku_MakeSharedKey(RakuRakuSharedKey *key);
BOOL RakuRaku_ParseSettings(u16 *msg);
BOOL RakuRaku_HexToBytes(u8 *out, const char *s, int len);
s32 RakuRaku_ExportSettings(void);
s32 RakuRaku_RunProtocol(void);
void RakuRaku_ThreadMain(void);
BOOL RakuRaku_AesKeyWrap(u8 *out, const u8 *in, u32 len, const u8 *key, u32 keylen);
BOOL RakuRaku_AesKeyUnwrap(u8 *out, const u8 *in, u32 len, const u8 *key, u32 keylen);
void RakuRaku_Xor64(const u8 *a, const u8 *b, u8 *out);
s32 rijndaelKeySetupEnc(u32 *rk, const u8 *key, s32 bits);
int rijndaelKeySetupDec(u32 *rk, const u8 *key, int bits);
void rijndaelEncrypt(const u32 *rk, int nr, const u8 *in, u8 *out);
void rijndaelDecrypt(const u32 *rk, int nr, const u8 *in, u8 *out);
void MD5Init_rakuraku(u8 *p0);
void MD5Update_rakuraku(MD5_CTX *ctx, const u8 *in, u32 len);
void MD5Final_rakuraku(u8 *digest, MD5_CTX *ctx);
void MD5Transform_rakuraku(MD5_CTX *ctx, const u8 *block);
void Encode_rakuraku(u8 *out, const u32 *in, u32 len);
void Decode_rakuraku(u32 *out, const u8 *in, u32 len);
void MD5_memcpy_rakuraku(u8 *dst, const u8 *src, u32 n);
void MD5_memset_rakuraku(s8 *dst, s32 c, u32 n);
void RakuRaku_CalcMd5(u8 *digest, const u8 *in, u32 len);
u64 RakuRaku_GetTimeMs(void);
void *RakuRaku_Calloc(u32 n, u32 size);
void RakuRaku_Free(s32 p0);
s32 RakuRaku_ByteToHex(char *buf, s32 v);
int RakuRaku_MacToString(char *buf, const s8 *mac);
s32 RakuRaku_Start(u32 prio, u32 a1, u32 a2, void *(*alloc)(u32), u32 a4, u32 stackSize);
s32 RakuRaku_Stop(void);
BOOL RakuRaku_GetStatus(s32 *out);
s32 RakuRaku_GetSettings(s32 p0);
void RakuRaku_NotifyStatus(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_RAKURAKU_RAKURAKU_H */
