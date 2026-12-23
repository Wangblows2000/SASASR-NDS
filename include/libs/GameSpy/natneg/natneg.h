#ifndef LIBS_GAMESPY_NATNEG_NATNEG_H
#define LIBS_GAMESPY_NATNEG_NATNEG_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/natneg/NATify.h"
#include "libs/GameSpy/types.h"

typedef struct B4_020afa80 B4_020afa80;
typedef struct ConnectPacket ConnectPacket;
typedef struct InAddr_020b0424 InAddr_020b0424;
typedef struct InitPacket InitPacket;
typedef struct Magic_020afbdc Magic_020afbdc;
typedef struct NAT NAT;
typedef struct NatNegPacket NatNegPacket;
typedef struct NatnegData NatnegData;
typedef struct NatnegStatics NatnegStatics;
typedef struct Neg_020afa80 Neg_020afa80;
typedef struct Neg_020afbdc Neg_020afbdc;
typedef struct Neg_020b013c Neg_020b013c;
typedef struct Neg_020b0384 Neg_020b0384;
typedef struct ReportPacket ReportPacket;
typedef struct SOCKADDR_IN SOCKADDR_IN;
typedef struct SOCSockAddrIn SOCSockAddrIn;
typedef struct Servers_020afbdc Servers_020afbdc;
typedef struct SockAddr_020b0384 SockAddr_020b0384;
typedef struct SockAddr_020b04d0 SockAddr_020b04d0;
typedef struct UnkInAddr_020afe04 UnkInAddr_020afe04;
typedef struct UnkStruct_020afb80_k UnkStruct_020afb80_k;
typedef struct UnkStruct_020afe04 UnkStruct_020afe04;
typedef struct UnkStruct_020afef0_tail UnkStruct_020afef0_tail;
typedef struct UnkStruct_020b0424_m UnkStruct_020b0424_m;
typedef struct UnkStruct_020b0594 UnkStruct_020b0594;
typedef struct _NATNegotiator _NATNegotiator;

#define NATNEG_MAGIC_LEN      6             /* fd fc 1e 66 6a b2 */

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

struct InitPacket {
    /* 000 */ u8 pad_0[0x7];
    /* 007 */ u8 unk_7;
    /* 008 */ u8 pad_8[0x4];
    /* 00c */ u8 porttype;
    /* 00d */ u8 clientindex;
    /* 00e */ u8 usegameport;
    /* 00f */ u8 localip[4];
    /* 013 */ u8 localport[2];
    /* 015 */ char gamename [0x32];  /* length sent: strlen + 0x16 in total for INIT; replies use 0x15 */
};

struct NatNegPacket {
    /* 000 */ u8 magic[NATNEG_MAGIC_LEN];  /* NNMagicData */
    /* 006 */ u8 version;  /* NN_PROTVER */
    /* 007 */ u8 packettype;
    /* 008 */ s32 cookie;  /* network order; the packet number in ADDRESS_REPLY */
    /* 00c */ union { InitPacket Init; ConnectPacket Connect; ReportPacket Report; } Packet;
};

struct NatnegData {
    /* 000 */ NatType natType;  /* start value unknown (6) */
    /* 004 */ SOCKET natDetectSock1;  /* (ours) -1; which one is the ERT and which the mapping socket is not */
    /* 008 */ SOCKET natDetectSock2;  /* (ours) -1; decidable, the function that opens them is not in the ROM */
};

struct NatnegStatics {
    /* 000 */ DArray negotiateList;  /* NULL until the first negotiation */
    /* 004 */ char *Matchup1Hostname;  /* override of natneg1, never written in the ROM */
    /* 008 */ NatMappingScheme natMappingScheme;  /* 0x08 = 02121714 */
    /* 00c */ NatDetectionResultsFunc natDetectionCallback;  /* (ours) */
    /* 010 */ u32 natDetectionStartTime;  /* (ours) */
    /* 014 */ char *Matchup3Hostname;
    /* 018 */ char *Matchup2Hostname;
    /* 01c */ BOOL natDetectionInProgress;  /* (ours) only set to the result of 020afef0, so it stays 0 */
    /* 020 */ u32 matchup3ip;  /* 0x20 = 0212172c */
    /* 024 */ u32 matchup2ip;  /* 0x24 = 02121730 */
    /* 028 */ u32 matchup1ip;  /* 0x28 = 02121734 */
    /* 02c */ NAT nat;  /* 0x2c = 02121738 */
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

struct InAddr_020b0424 {
    u32 addr;
};

struct UnkStruct_020b0594 {
    s32 sock;
    s32 f4;
    s32 f8;
    u8 padc[4];
    s32 f10;
    s32 f14[4];
    u8 pad24[8];
    u32 f2c;
    u8 pad30[8];
    void (*f38)(s32, void *);
    void (*f3c)(s32, s32, void *, void *);
    void *f40;
    s32 f44;
    s32 f48;
    u8 f4c[4];
};

struct UnkStruct_020afef0_tail { u8 pad0[0xc]; s32 unkc; s32 unk10; };

typedef void (*Cb_020b013c)(s32 a, s32 b, void *res, s32 c);

struct Neg_020b013c {
    s32 sock;           /* 0x00 */
    s32 gameSock;       /* 0x04 */
    s32 f8;             /* 0x08 */
    u8 padC[4];
    s32 state;          /* 0x10 */
    u8 pad14[0x24 - 0x14];
    s32 retries;        /* 0x24 */
    s32 maxRetries;     /* 0x28 */
    u32 sendTime;       /* 0x2c */
    u32 peerIp;         /* 0x30 */
    u16 peerPort;       /* 0x34 */
    u8 pad36[0x3c - 0x36];
    Cb_020b013c cb;     /* 0x3c */
    s32 cbArg3;         /* 0x40 */
    s32 cbArg0;         /* 0x44 */
    s32 cbArg1;         /* 0x48 */
    u8 result[4];       /* 0x4c */
};

struct SockAddr_020b04d0 {
    u8 len;
    u8 family;
    u16 port;
    InAddr_020b0424 ip;
};

struct UnkStruct_020b0424_m {
    u8 pad0[0xc];
    u32 ip;             /* 0x0c */
    u16 port;           /* 0x10 */
    u8 f12;
    u8 f13;
};

struct Neg_020b0384 {
    s32 sock;           /* 0x00 */
    s32 gameSock;       /* 0x04 */
    u32 cookie;         /* 0x08 */
    s32 clientIndex;    /* 0x0c */
};

struct SockAddr_020b0384 {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
};

struct Magic_020afbdc {
    u8 b[6];
};

struct Neg_020afbdc {
    s32 sock;           /* 0x00 */
    s32 gameSock;       /* 0x04 */
    u32 cookie;         /* 0x08 */
    s32 clientIndex;    /* 0x0c */
    u8 pad10[4];
    s32 f14;            /* 0x14 */
    s32 f18;            /* 0x18 */
    s32 f1c;            /* 0x1c */
    s32 f20;            /* 0x20 */
    s32 f24;            /* 0x24 */
    s32 retries;        /* 0x28 */
    u32 sendTime;       /* 0x2c */
};

struct Servers_020afbdc {
    u8 pad0[0x20];
    u32 ip2;    /* 0x20 */
    u32 ip1;    /* 0x24 */
    u32 ip0;    /* 0x28 */
};

struct UnkInAddr_020afe04 {
    u32 addr;
};

struct UnkStruct_020afe04 {
    s32 sock0;
    s32 sock1;
    u32 f8;
    u8 padc[4];
    s32 state;
    u8 pad14[0x14];
    s32 f28;
    u32 f2c;
    UnkInAddr_020afe04 ip;
    u16 port;
    u8 f36;
    u8 f37;
};

struct B4_020afa80 {
    u8 b[4];
};

struct Neg_020afa80 {
    s32 sock;           /* 0x00 */
    s32 gameSock;       /* 0x04 */
    u32 cookie;         /* 0x08 */
    s32 clientIndex;    /* 0x0c */
    u8 pad10[0x44 - 0x10];
    s32 f44;            /* 0x44 */
};

struct UnkStruct_020afb80_k { u8 b[8]; };

#ifdef __cplusplus
extern "C" {
#endif

extern NatnegData sData_natneg;
extern char data_0211185c[];
extern char data_02111884[];
extern char data_021118a4[];
extern char data_021118c4[];
extern char data_021118e4[];
extern char data_02111904[];
extern char data_02111934[];
extern u8 data_0211193c[];
extern u8 data_02111958[];
extern u8 data_02111974[];
extern char data_02111990[];
extern char data_021119a8[];
extern char data_021119c8[];
extern char data_021119e0[];
extern char data_021119f4[];
extern char data_02111a00[];
extern char data_02111a18[];
extern char data_02111a30[];
extern char data_02111a64[];
extern char data_02111a98[];
extern char data_02111aac[];
extern char data_02111ac8[];
extern char data_02111ad4[];
extern char data_02111ae4[];
extern Servers_020afbdc sStatics_natneg;
extern B4_020afa80 natMappingScheme;
extern u32 matchup3ip;
extern u32 matchup2ip;
extern u32 matchup1ip;
extern NAT sNat_natneg;
extern UnkStruct_020afef0_tail data_021217b8;
extern u8 sRecvBuffer_natneg[];

_NATNegotiator *FindNegotiatorForCookie(s32 key);
_NATNegotiator *AddNegotiator(void);
void RemoveNegotiator(void *p);
void NNFreeNegotiateList(void);
s32 CheckMagic(s32 p0);
s32 SendPacket(s32 sock, u32 addr, s32 port, const void *data, s32 len);
u32 GetLocalIP_natneg(void);
u16 GetLocalPort_natneg(s32 sock);
void SendReportPacket(Neg_020afa80 *n);
void StartReport(_NATNegotiator *o, s32 res, s32 res2, UnkStruct_020afb80_k *key);
void SendInitPackets(Neg_020afbdc *n);
void SendPingPacket(UnkStruct_020afe04 *c);
BOOL NatDetectionThink(s32 h);
s32 NameToIp(s32 p0);
s32 ResolveServer(const char *name, s32 arg);
BOOL ResolveServers(void);
s32 NNBeginNegotiationWithSocket(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
void NNCancel(void);
void NegotiateThink(Neg_020b013c *n);
void NNThink(void);
void SendConnectAck(Neg_020b0384 *n, SockAddr_020b0384 *from);
void ProcessConnectPacket(_NATNegotiator *c, UnkStruct_020b0424_m *m, void *addr);
void ProcessPingPacket(_NATNegotiator *c, UnkStruct_020b0424_m *m, SockAddr_020b04d0 *from);
void ProcessInitPacket(UnkStruct_020b0594 *c, InitPacket *m, SOCSockAddrIn *from);
void NNProcessData(u8 *buf, s32 len, SOCSockAddrIn *from);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_NATNEG_NATNEG_H */
