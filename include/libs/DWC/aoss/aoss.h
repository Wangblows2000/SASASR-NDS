#ifndef LIBS_DWC_AOSS_AOSS_H
#define LIBS_DWC_AOSS_AOSS_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/ac/ac_main.h"
#include "libs/DWC/aoss/aoss_wlan.h"

typedef struct AossApEntry AossApEntry;
typedef struct AossApList AossApList;
typedef struct AossCipherBody AossCipherBody;
typedef struct AossConnection AossConnection;
typedef struct AossConnectionState AossConnectionState;
typedef struct AossPacketHeader AossPacketHeader;
typedef struct AossPacketId AossPacketId;
typedef struct AossPskInfo AossPskInfo;
typedef struct AossRc4 AossRc4;
typedef struct AossReceiveBuffer AossReceiveBuffer;
typedef struct AossRecord AossRecord;
typedef struct AossRequest AossRequest;
typedef struct AossResultPsk AossResultPsk;
typedef struct AossResultWep128 AossResultWep128;
typedef struct AossResultWep64 AossResultWep64;
typedef struct AossSection AossSection;
typedef struct AossSecurityInfo AossSecurityInfo;
typedef struct AossSendParams AossSendParams;
typedef struct AossServerInfo AossServerInfo;
typedef struct AossSettings AossSettings;
typedef struct AossState AossState;
typedef struct AossTimeVal AossTimeVal;
typedef struct AossWepInfo AossWepInfo;
typedef struct DWCiInitState DWCiInitState;
typedef struct DWCiMemFunc DWCiMemFunc;
typedef struct DWCiMemHeader DWCiMemHeader;
typedef struct DWCiServerTime DWCiServerTime;
typedef struct SOCConfig SOCConfig;
typedef struct SOCSockAddrIn SOCSockAddrIn;
typedef struct UnkStruct_0207693c UnkStruct_0207693c;
typedef struct UnkStruct_0207693c_e UnkStruct_0207693c_e;
typedef struct UnkStruct_020769b8 UnkStruct_020769b8;
typedef struct UnkStruct_02076cac UnkStruct_02076cac;
typedef struct UnkStruct_02076e88 UnkStruct_02076e88;
typedef struct UnkStruct_02076ed4 UnkStruct_02076ed4;
typedef struct UnkStruct_02077584 UnkStruct_02077584;
typedef struct UnkStruct_02077bf4 UnkStruct_02077bf4;
typedef struct W233Ctx2 W233Ctx2;
typedef struct W233Pair W233Pair;
typedef struct W25PktHdr W25PktHdr;
typedef struct W25Pkt_AOSS_HandleFinishReply W25Pkt_AOSS_HandleFinishReply;
typedef struct W25Pkt_AOSS_HandlePacket W25Pkt_AOSS_HandlePacket;
typedef struct W60Body_02076d50 W60Body_02076d50;
typedef struct W60Hdr_02076af8 W60Hdr_02076af8;
typedef struct W60Hdr_02076bd4 W60Hdr_02076bd4;
typedef struct W60Msg_02076d50 W60Msg_02076d50;
typedef struct W60Obj_020771f0 W60Obj_020771f0;
typedef struct W60Opt_020771f0 W60Opt_020771f0;
typedef struct W60Out_02076fb4 W60Out_02076fb4;
typedef struct W60Pkt_02076af8 W60Pkt_02076af8;
typedef struct W60Pkt_02076bd4 W60Pkt_02076bd4;

typedef enum DWCInitMode {
    DWC_INIT_MODE_DEVELOPMENT = 0,
    DWC_INIT_MODE_PRODUCTION = 1
} DWCInitMode;

typedef enum DWCInitResult {
    DWC_INIT_RESULT_NOERROR = 0,
    DWC_INIT_RESULT_CREATE_USERID = 1,
    DWC_INIT_RESULT_DESTROY_USERID = 2,
    DWC_INIT_RESULT_DESTROY_OTHER_SETTING = 3,
    DWC_INIT_RESULT_LACK_OF_MEMORY = 4
} DWCInitResult;

typedef enum DWCIngamesnCheckResult {
    DWC_INGAMESN_NOT_CHECKED = 0,
    DWC_INGAMESN_VALID = 1,
    DWC_INGAMESN_INVALID = 2
} DWCIngamesnCheckResult;

typedef enum AossSecurityType {
    AOSS_SECURITY_WEP64 = 1,
    AOSS_SECURITY_WEP128 = 2,
    AOSS_SECURITY_PSK_A = 4,
    AOSS_SECURITY_PSK_B = 8
} AossSecurityType;

typedef enum AossProtocolState {
    AOSS_STATE_INIT = 0,
    AOSS_STATE_SECURITY = 1,
    AOSS_STATE_FINISH = 2,
    AOSS_STATE_DONE = 100
} AossProtocolState;

typedef enum AossProgress {
    AOSS_PROGRESS_NONE = -1,
    AOSS_PROGRESS_SCAN = 0,
    AOSS_PROGRESS_CONNECT = 1,
    AOSS_PROGRESS_SEND_INIT = 2,
    AOSS_PROGRESS_SEND_SECURITY = 3,
    AOSS_PROGRESS_RECONNECT = 4,
    AOSS_PROGRESS_SEND_FINISH = 5
} AossProgress;

typedef enum AossResult {
    AOSS_RESULT_OK = 0,
    AOSS_RESULT_NO_AP = 1,
    AOSS_RESULT_SEVERAL_APS = 2,
    AOSS_RESULT_INIT_TIMEOUT = 3,
    AOSS_RESULT_SECURITY_TIMEOUT = 4,
    AOSS_RESULT_FINISH_TIMEOUT = 5,
    AOSS_RESULT_BAD_SETTINGS = 6,
    AOSS_RESULT_SERVER_CODE_2 = 7,
    AOSS_RESULT_SERVER_CODE_3 = 8,
    AOSS_RESULT_ERROR = 15
} AossResult;

typedef enum AossError {
    AOSS_ERROR_NONE = 1,
    AOSS_ERROR_NO_MEMORY = 2,
    AOSS_ERROR_CLIENT_INFO = 3,
    AOSS_ERROR_SOCKET_OPTION = 11,
    AOSS_ERROR_NETWORK_START = 12,
    AOSS_ERROR_INIT_TIMEOUT = 15,
    AOSS_ERROR_SECURITY_TIMEOUT = 16,
    AOSS_ERROR_FINISH_TIMEOUT = 17,
    AOSS_ERROR_CHECKSUM = 18,
    AOSS_ERROR_NO_WEP64_REQUEST = 19,
    AOSS_ERROR_SERVER_CODE_2 = 20,
    AOSS_ERROR_SERVER_CODE_3 = 21,
    AOSS_ERROR_SERVER_INFO = 22,
    AOSS_ERROR_SERVER_OTHER = 24,
    AOSS_ERROR_SEND = 4096
} AossError;

typedef enum AossPacketType {
    AOSS_PACKET_INIT_REQUEST = 4096,
    AOSS_PACKET_INIT_REPLY = 4112,
    AOSS_PACKET_SECURITY_REQUEST = 8192,
    AOSS_PACKET_SECURITY_REPLY = 8208,
    AOSS_PACKET_FINISH_REQUEST = 12288,
    AOSS_PACKET_FINISH_REPLY = 12304
} AossPacketType;

typedef enum AossPacketFlags {
    AOSS_PACKET_ENCRYPTED = 1,
    AOSS_PACKET_CAN_ENCRYPT = 16
} AossPacketFlags;

typedef enum AossSectionType {
    AOSS_SECTION_CLIENT_INFO = 0,
    AOSS_SECTION_SERVER_INFO = 1,
    AOSS_SECTION_WANTED = 2,
    AOSS_SECTION_WEP64 = 3,
    AOSS_SECTION_WEP128 = 4,
    AOSS_SECTION_PSK_A = 5,
    AOSS_SECTION_PSK_B = 6,
    AOSS_SECTION_RESULT = 7,
    AOSS_SECTION_NETWORK_1 = 8,
    AOSS_SECTION_NETWORK_0 = 9,
    AOSS_SECTION_10 = 10
} AossSectionType;

typedef enum AossRecordType {
    AOSS_RECORD_SERVER_TEXT_0 = 0,
    AOSS_RECORD_SERVER_TEXT_1 = 1,
    AOSS_RECORD_SERVER_2 = 2,
    AOSS_RECORD_SERVER_3 = 3,
    AOSS_RECORD_SERVER_4 = 4,
    AOSS_RECORD_AP_ADDRESS = 5,
    AOSS_RECORD_NETMASK = 6,
    AOSS_RECORD_WEP64_KEY = 16,
    AOSS_RECORD_WEP64_SSID = 21,
    AOSS_RECORD_WEP128_KEY = 32,
    AOSS_RECORD_WEP128_SSID = 37,
    AOSS_RECORD_PSK_A_KEY = 48,
    AOSS_RECORD_PSK_A_SSID = 53,
    AOSS_RECORD_PSK_B_KEY = 64,
    AOSS_RECORD_PSK_B_SSID = 69,
    AOSS_RECORD_CLIENT_NAME = 80,
    AOSS_RECORD_60 = 96,
    AOSS_RECORD_70 = 112
} AossRecordType;

struct AossApList {
    /* 000 */ s32 count;
    /* 004 */ AossApEntry entries[1];
};

struct AossCipherBody {
    /* 000 */ u16 length;  /* of the data */
    /* 002 */ u16 iv;  /* random, first two bytes of the RC4 key */
    /* 004 */ u8 data[1];
};

struct AossConnection {
    /* 000 */ s32 isConnected;
    /* 004 */ AossApEntry ap;
};

struct AossConnectionState {
    /* 000 */ s32 socket;  /* 1 = none */
    /* 004 */ s32 progress;  /* AossProgress */
    /* 008 */ SOCConfig config;  /* sAossSocketConfig */
};

struct AossPacketId {
    /* 000 */ u8 macAddress[6];  /* of the client, in both directions */
    /* 006 */ u16 number;  /* random in the request; the reply has it plus one */
};

struct AossPacketHeader {
    /* 000 */ u16 version;  /* 1; packets with 0 are ignored */
    /* 002 */ u16 unk_2;  /* sent as 0 */
    /* 004 */ u16 unk_4;  /* sent as 0 */
    /* 006 */ u16 type;  /* AossPacketType */
    /* 008 */ u16 unk_8;  /* sent as 0 */
    /* 00a */ u16 bodyLength;  /* rewritten with the plain length after decryption */
    /* 00c */ u16 flags;  /* AossPacketFlags */
    /* 00e */ u8 checksum;  /* of the plain body, see AOSS_CalcChecksum */
    /* 00f */ u8 protocol;  /* AOSS_PROTOCOL */
    /* 010 */ AossPacketId id;
};

struct AossPskInfo {
    /* 000 */ u32 unk_0;
    /* 004 */ u32 keyLength;
    /* 008 */ char ssid [0x28];
    /* 030 */ char key [0x40];
};

struct AossRc4 {
    /* 000 */ u32 i;
    /* 004 */ u32 j;
    /* 008 */ u8 *state;  /* size bytes, not 256 */
    /* 00c */ u32 size;  /* length of the message; all indexes are modulo this */
};

struct AossReceiveBuffer {
    /* 000 */ s32 socket;
    /* 004 */ u32 length;  /* swapped result of the receive call, not read */
    /* 008 */ u32 unk_8;
    /* 00c */ AossPacketHeader header;  /* up to 5dch bytes; first section at 24h */
};

struct AossRecord {
    /* 000 */ u8 type;  /* AossRecordType */
    /* 001 */ u8 unk_1;  /* sent as 1 for the name, 0 for record 60h */
    /* 002 */ u16 length;  /* of data */
    /* 004 */ u16 next;  /* offset of the next record from the first one, 0 = last */
    /* 006 */ u8 data[1];
};

struct AossResultWep64 {
    /* 000 */ u8 key[4][6];
    /* 018 */ char ssid [0x21];
};

struct AossResultWep128 {
    /* 000 */ u8 key[4][0xe];
    /* 038 */ char ssid [0x21];
};

struct AossResultPsk {
    /* 000 */ char key [0x40];
    /* 040 */ char ssid [0x21];
};

struct AossSettings {
    /* 000 */ AossResultWep64 wep64;
    /* 039 */ AossResultWep128 wep128;
    /* 092 */ AossResultPsk psk[2];  /* AOSS_SECURITY_PSK_A, _B */
};

struct AossRequest {
    /* 000 */ u16 securityTypes;  /* in: wanted types (AossSecurityType), out: received types */
    /* 002 */ u8 nameRecordType;  /* 50h; type of the client name record */
    /* 003 */ u8 pad_3;
    /* 004 */ u16 nameLength;  /* 1..100h with the terminating zero; "NINTENDO-DS" is 0ch */
    /* 006 */ char name [0x100];  /* last used byte must be 0 */
    /* 106 */ s16 joinTries;  /* scan and connect attempts, -1 = 10, 0 is refused */
    /* 108 */ s16 joinWait;  /* ms between them, -1 = 100 */
    /* 10a */ s16 replyTries;  /* unanswered requests allowed, -1 = 10, 0 is refused */
    /* 10c */ s16 replyWait;  /* ms between them, -1 = 100 */
    /* 10e */ s16 replyTimeout;  /* ms for one reply, -1 = 2000 */
    /* 110 */ u8 macAddress[6];  /* OS_GetMacAddress */
    /* 116 */ u8 result;  /* AossResult */
    /* 117 */ AossSettings settings;
    /* 26b */ u8 pad_26b;
};

struct AossSection {
    /* 000 */ u8 type;  /* AossSectionType */
    /* 001 */ u8 unk_1;
    /* 002 */ u16 length;  /* without these four bytes */
    /* 004 */ union { u32 value; u8 data[1]; } u;  /* types 2 and 7: one word; 0 and 1: records at once; 8 and 9: sections; 3..6 and 10: two unknown bytes, then records from offset 6 (02076fb4, 02077108, 020771c0) */
};

struct AossWepInfo {
    /* 000 */ u32 unk_0;
    /* 004 */ u32 keyLength;
    /* 008 */ char ssid [0x28];
    /* 030 */ u8 key[4][0x40];
};

struct AossSecurityInfo {
    /* 000 */ u8 unk_0[8];
    /* 008 */ AossWepInfo wep64;  /* data_0211e43c */
    /* 138 */ AossWepInfo wep128;  /* data_0211e56c */
    /* 268 */ AossPskInfo psk[2];  /* data_0211e69c, data_0211e70c */
    /* 348 */ u8 unk_348[8];
};

struct AossSendParams {
    /* 000 */ s8 checksum;
    /* 001 */ u8 pad_1[0x1];
    /* 002 */ s16 flags;
    /* 004 */ s16 length;
};

struct AossServerInfo {
    /* 000 */ char text0 [0x80];
    /* 080 */ char text1 [0x80];
    /* 100 */ u8 record2[0x80];  /* only 4 bytes are cleared before parsing */
    /* 180 */ u8 record70[2][0x80];  /* AOSS_unk_020771c0, by section index */
};

struct AossState {
    /* 000 */ BOOL isEncrypted;  /* from the init reply, argument of AOSS_WriteBody */
    /* 004 */ struct AossApList *apList;
    /* 008 */ BOOL isRandSeeded;
    /* 00c */ struct AossConnection *connection;
    /* 010 */ s32 error;  /* AossError */
    /* 014 */ u8 *packet;  /* AOSS_WORK_SIZE bytes, sending and receiving */
    /* 018 */ u32 randState;
    /* 01c */ u32 randMultiplier;  /* 5d588b65h */
    /* 020 */ u32 randIncrement;  /* 00269ec3h */
    /* 024 */ const char *clientName;  /* AossRequest.name */
    /* 028 */ u32 clientNameLength;
    /* 02c */ u32 wantedTypes;  /* AossRequest.securityTypes & 0fh */
    /* 030 */ u32 receivedTypes;
    /* 034 */ u32 apAddress;  /* host order; AOSS_SETUP_AP_ADDR until the init reply */
    /* 038 */ u32 netmask;  /* host order */
    /* 03c */ s8 hasOwnAddress;  /* 1 after the restart with the address next to apAddress; 0 = send as broadcast */
    /* 03d */ s8 nameRecordType;
};

struct AossTimeVal {
    /* 000 */ s32 seconds;  /* 4 */
    /* 004 */ s32 microseconds;
};

struct DWCiInitState {
    /* 000 */ u32 gameCode;  /* 'CS3P' (43533350h) given to DWC_InitForProduction */
    /* 004 */ BOOL isInitialized;  /* set to 1 at the end of DWCi_Init, never read */
};

typedef void (*DWCFreeEx)(int category, void *ptr, u32 size);

typedef void *(*DWCAllocEx)(int category, u32 size, int align);

struct DWCiMemFunc {
    /* 000 */ DWCFreeEx free;
    /* 004 */ DWCAllocEx alloc;
};

struct DWCiMemHeader {
    /* 000 */ u32 magic;  /* DWC_MEM_MAGIC, written but not checked */
    /* 004 */ u32 size;  /* user size without the header */
    /* 008 */ u8 pad_8[0x18];
};

struct DWCiServerTime {
    /* 000 */ BOOL isValid;
    /* 004 */ s64 localTime;  /* RTC seconds since 2000 when the reply came */
    /* 00c */ s64 offset;  /* localTime - server time, seconds */
};

struct SOCSockAddrIn {
    /* 000 */ u8 len;
    /* 001 */ u8 family;  /* 2 = internet */
    /* 002 */ u16 port;  /* network byte order */
    /* 004 */ u32 addr;  /* network byte order */
};

struct UnkStruct_0207693c_e {
    u32 id;
    char name[0x4c];
    u32 flags;
};

struct UnkStruct_0207693c {
    u32 count;
    UnkStruct_0207693c_e e[1];
};

struct UnkStruct_02076e88 {
    u8 addr[6];
    u16 f6;
};

struct W60Body_02076d50 {
    u16 len;      /* 0x00 */
    u16 f2;       /* 0x02 */
    u8 data[4];   /* 0x04 */
};

struct W60Msg_02076d50 {
    u8 pad0[6];
    u16 f6;       /* 0x06 */
    u8 pad8[2];
    u16 fa;       /* 0x0a */
    u16 fc;       /* 0x0c */
    u8 fe;        /* 0x0e */
    u8 padf;
    u8 f10[8];    /* 0x10 */
    W60Body_02076d50 body;  /* 0x18 */
};

struct W25PktHdr {
    u16 f0;
    u8 pad2[4];
    u16 f6;
    u8 pad8[7];
    u8 fF;
    u8 f10[8];
    AossSection body;
};

struct W25Pkt_AOSS_HandleFinishReply {
    u8 pad0[0xc];
    W25PktHdr h;
};

struct UnkStruct_02076cac {
    u8 pad0[0x10];
    u8 f10[8];
};

struct W60Hdr_02076af8 {
    u8 pad0[0xc];
    u16 f0c;    /* 0x0c */
    u8 pad0e[2];
    u8 f10[4];  /* 0x10 */
};

struct W60Pkt_02076af8 {
    u8 pad0[0xc];
    W60Hdr_02076af8 hdr;  /* 0x0c */
    u8 pad20[4];
    AossSection rec;  /* 0x24 */
};

struct W25Pkt_AOSS_HandlePacket {
    u8 pad0[0xc];
    AossPacketHeader h;
};

struct W60Hdr_02076bd4 {
    u8 pad0[0xa];
    u16 f0a;    /* 0x0a */
    u16 f0c;    /* 0x0c */
    u8 pad0e[2];
    u8 f10[4];  /* 0x10 */
};

struct W60Pkt_02076bd4 {
    u8 pad0[0xc];
    W60Hdr_02076bd4 hdr;  /* 0x0c */
    u8 pad20[4];
    AossSection rec;  /* 0x24 */
};

struct UnkStruct_020769b8 {
    u32 len;
    char name[0x20];
    u32 f24;
    u32 len2;
    char name2[0xe];
};

struct W60Opt_020771f0 {
    u8 type;      /* 0x00 */
    u8 pad1;
    u16 len;      /* 0x02 */
};

struct W60Obj_020771f0 {
    u8 pad0[8];
    u8 a[0x130];   /* 0x008 */
    u8 b[0x130];   /* 0x138 */
    u8 c[0x70];    /* 0x268 */
    u8 d[0x78];    /* 0x2d8 */
};

struct UnkStruct_02076ed4 {
    u8 f0[0x80];
    u8 f80[0x80];
    u8 f100[4];
};

struct W60Out_02076fb4 {
    u8 pad0[4];
    u32 len;          /* 0x04 */
    char name[0x28];  /* 0x08 */
    u8 a[0x40];       /* 0x30 */
    u8 b[0x40];       /* 0x70 */
    u8 c[0x40];       /* 0xb0 */
    u8 d[0x40];       /* 0xf0 */
};

struct W233Ctx2 {
    u8 pad[0x1c];
    s8 f1c;
};

struct W233Pair {
    s16 v[2];
};

struct UnkStruct_02077bf4 {
    u32 f0;
    u32 f4;
};

struct UnkStruct_02077584 {
    u8 pad0[0x10];
    u8 f10[8];
};

#ifdef __cplusplus
extern "C" {
#endif

extern const W233Pair data_020fac30;
extern u8 kAossSectionTypes[];
extern s32 sAossConnectionState;
extern u8 sAossSocketConfig[];
extern char data_0210d4d0[];
extern char data_0210d4dc[];
extern AossState *sAossState;
extern W233Ctx2 data_0211dd94;
extern u8 data_0211dd98[];
extern AossServerInfo sAossServerInfo;
extern u8 sAossCrc32Table[];
extern u8 sAossSecurityInfo[];
extern AossWepInfo data_0211e43c;
extern AossWepInfo data_0211e56c;
extern AossWepInfo data_0211e69c;
extern AossWepInfo data_0211e70c;
extern u8 sAossSessionId[];
extern u8 sAossRc4Key[];
extern u8 data_0211eade[];
extern u8 data_0211eb4c[];

void AOSS_Alloc(s32 p0);
void AOSS_Free(s32 p0);
s32 AOSS_Run(AossRequest *o);
s32 AOSS_RunProtocol(AossRequest *o);
s32 AOSS_GetNextHostAddress(s32 p0, s32 p1);
void AOSS_FreeWlanInfo(void);
void AOSS_InitState(u8 *p0);
void AOSS_SetError(s32 p0);
s32 AOSS_GetError(void);
s32 AOSS_ExportSettings(u16 *p);
s32 AOSS_CheckPrintable(const u8 *s, s32 n);
s32 AOSS_CheckApList(UnkStruct_0207693c *c);
s32 AOSS_InitApConfig(UnkStruct_020769b8 *s);
void AOSS_MakePacketIds(s32 n, AossPacketId *e, const void *src);
s32 AOSS_SetProgress(s32 p0);
s32 AOSS_HandlePacket(s32 a, W25Pkt_AOSS_HandlePacket *p, s32 *cnt, void *x);
s32 AOSS_HandleInitReply(s32 a, W60Pkt_02076af8 *pkt, s32 *cnt, u32 d);
s32 AOSS_HandleSecurityReply(s32 a, W60Pkt_02076bd4 *pkt, s32 *cnt, u8 *d);
s32 AOSS_HandleFinishReply(s32 a, W25Pkt_AOSS_HandleFinishReply *p, s32 *cnt, UnkStruct_02076cac *x);
s32 AOSS_DecodePacket(W60Msg_02076d50 *o);
s32 AOSS_CheckSessionMac(s32 type, const u8 *mac);
s32 AOSS_CheckReplyId(UnkStruct_02076e88 *a, UnkStruct_02076e88 *b);
s32 AOSS_ParseServerInfo(u8 *src, UnkStruct_02076ed4 *out);
u32 AOSS_ReadLittleEndian(const u8 *p, s32 n);
s32 AOSS_ParseWepSection(u8 *msg, W60Out_02076fb4 *o);
s32 AOSS_ParsePskSection(u8 *src, AossPskInfo *out);
s32 AOSS_unk_020771c0(u8 *src, void *dst);
s32 AOSS_ParseSecurityInfo(s32 idx, W60Opt_020771f0 *p, s32 len, W60Obj_020771f0 *base, u8 *extra);
s32 AOSS_IsEncryptionSupported(s32 p0);
s32 AOSS_SendRequest(s32 mode, void *a, void *b, void *c);
s32 AOSS_SendInitRequest(s32 unused, const void *src, void *dst);
s32 AOSS_SendSecurityRequest(s32 unused, const u8 *src, void *dst);
s32 AOSS_SendFinishRequest(void *a, UnkStruct_02077584 *b, void *c);
s16 AOSS_WriteClientInfo(u8 *out);
void AOSS_WriteBody(s32 mode, AossCipherBody *out, const void *src, s16 *lenp, u16 *flag, void *x);
void AOSS_WriteHeader(AossPacketHeader *h, s32 a, s32 b, s32 c, s8 d, s8 e, const void *key);
s32 AOSS_SendPacket(void *buf, u32 len, s32 flag, void *dst);
s32 AOSS_EncryptBody(const u8 *src, u8 *dst, u32 len, u8 *cksum, void *ivout, const void *key, u32 keylen);
s32 AOSS_DecryptBody(const u8 *src, u8 *dst, u32 len, u8 cksum, const void *iv, const void *key, u32 keylen);
void AOSS_Rc4Init(AossRc4 *c, const u8 *key, u32 keylen, u32 n);
void AOSS_Rc4Crypt(AossRc4 *c, u8 *out, const u8 *in, u32 len);
u8 AOSS_Rc4NextByte(AossRc4 *c);
s32 AOSS_CalcChecksum(s32 p0, s32 p1);
u32 AOSS_UpdateCrc32(u32 crc, const u8 *p, s32 len, s32 ready, u32 *table);
void AOSS_MakeCrc32Table(s32 unused, u32 *table);
s32 AOSS_ScrambleId(u8 *buf, s32 len, const char *key, s32 keylen);
void AOSS_MakeScrambleMask(s32 round, char *out, s32 len, const char *key, s32 keylen);
void AOSS_XorSecondHalf(const char *tmp, u8 *buf, s32 len);
void AOSS_SwapHalves(s32 p0, s32 p1, s32 p2);
s32 AOSS_SocketAlloc(s32 p0, s32 p1);
void AOSS_SocketFree(s32 p0, s32 p1);
s32 AOSS_StartNetwork(u32 a, u32 b, u32 c);
s32 AOSS_StopNetwork(void);
s32 AOSS_MemCmp(const u8 *a, const u8 *b, s32 n);
void AOSS_MemCpy(s32 p0, s32 p1, s32 p2);
void AOSS_MemSet(s32 p0, s32 p1);
s32 AOSS_RecvFrom(void *s, void *buf, s32 len, s32 flags, SOCSockAddrIn *sa, u32 *salen);
void AOSS_Select(void *unused, UnkStruct_02077bf4 *src, u32 x, u32 y, s32 *t);
s32 AOSS_SendTo(void *s, const void *buf, s32 len, s32 flags, SOCSockAddrIn *sa, u32 salen);
void AOSS_SetSockOpt(void);
void AOSS_Socket(void);
void AOSS_Bind(s32 p0, u8 *p1, s32 p2);
void AOSS_CloseSocket(void);
u32 AOSS_HToNl(u32 x);
u16 AOSS_HToNs(s32 x);
u32 AOSS_NToHl(u32 x);
u16 AOSS_NToHs(s32 x);
s32 AOSS_StrLen(const s8 *s);
u16 AOSS_Rand(void);
void AOSS_FdZero(u8 *p0);
void AOSS_FdSet(s32 p0, u8 *p1);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_AOSS_AOSS_H */
