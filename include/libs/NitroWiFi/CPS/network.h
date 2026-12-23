#ifndef LIBS_NITROWIFI_CPS_NETWORK_H
#define LIBS_NITROWIFI_CPS_NETWORK_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Graphics/Ui/UiParticlePool.h"
#include "libs/DWC/auth/dwc_auth.h"

typedef struct ArpEntry ArpEntry;
typedef struct ArpPacket ArpPacket;
typedef struct CPSConfig CPSConfig;
typedef struct CPSRand32Context CPSRand32Context;
typedef struct CPSSackBlock CPSSackBlock;
typedef struct CPSSoc CPSSoc;
typedef struct CPSSslConnection CPSSslConnection;
typedef struct DhcpMessage DhcpMessage;
typedef struct DnsQuery DnsQuery;
typedef struct EtherHeader EtherHeader;
typedef struct FragEntry FragEntry;
typedef struct IcmpHeader IcmpHeader;
typedef struct IpHeader IpHeader;
typedef struct MATHRandContext32 MATHRandContext32;
typedef struct OSThread OSThread;
typedef struct SOCInAddr SOCInAddr;
typedef struct SOCLSocket SOCLSocket;
typedef struct SOCPollFd SOCPollFd;
typedef struct TcpHeader TcpHeader;
typedef struct UdpHeader UdpHeader;
typedef struct UnkLcg_020bc76c UnkLcg_020bc76c;
typedef struct UnkStruct_02121dd8_CPS_SocGetEport UnkStruct_02121dd8_CPS_SocGetEport;
typedef struct UnkStruct_02129724_DWCi_Auth_StartRequest UnkStruct_02129724_DWCi_Auth_StartRequest;
typedef struct UnkStruct_ArpTime UnkStruct_ArpTime;
typedef struct W41Pcb W41Pcb;
typedef struct W41Seg W41Seg;
typedef struct W68ArpPkt W68ArpPkt;
typedef struct W68IpHdr_dispatch_udp W68IpHdr_dispatch_udp;
typedef struct W68Sock12 W68Sock12;
typedef struct W68UdpHdr W68UdpHdr;
typedef struct WlanRecord WlanRecord;

#define IP_LOOPBACK      0x7f000001
#define IP_BROADCAST     0xffffffff
#define IP_FRAG_PAYLOAD  1480
#define DELAYED_ACK_TICKS 0x1991b   /* OS_MilliSecondsToTicks(200) */

typedef enum SOCFamily {
    SOC_AF_INET = 2
} SOCFamily;

typedef enum SOCFcntlCommand {
    SOC_F_GETFL = 3,
    SOC_F_SETFL = 4
} SOCFcntlCommand;

typedef enum SOCPollFlags {
    SOC_POLLRDNORM = 1,
    SOC_POLLWRNORM = 8,
    SOC_POLLERR = 32,
    SOC_POLLHUP = 64,
    SOC_POLLNVAL = 128
} SOCPollFlags;

typedef enum CPSSocState {
    CPS_STATE_CLOSED = 0,
    CPS_STATE_LISTEN = 1,
    CPS_STATE_SYN_SENT = 2,
    CPS_STATE_SYN_RCVD = 3,
    CPS_STATE_ESTABLISHED = 4,
    CPS_STATE_LAST_ACK = 6,
    CPS_STATE_FIN_WAIT_1 = 7,
    CPS_STATE_FIN_WAIT_2 = 8,
    CPS_STATE_CLOSING = 9,
    CPS_STATE_DATAGRAM = 10,
    CPS_STATE_PING = 11
} CPSSocState;

typedef enum CPSSocWait {
    CPS_WAIT_NONE = 0,
    CPS_WAIT_CONNECT = 1,
    CPS_WAIT_TCP_DATA = 2,
    CPS_WAIT_DATAGRAM = 3
} CPSSocWait;

typedef enum CPSModeFlags {
    CPS_MODE_FIXED_IP = 1,
    CPS_MODE_USER_DNS = 2
} CPSModeFlags;

typedef enum CPSNoIpReasonCode {
    CPS_NOIP_CLEANUP = 0,
    CPS_NOIP_LINK_OFF = 1,
    CPS_NOIP_DHCP_RUNNING = 2,
    CPS_NOIP_LEASE_EXPIRED = 3,
    CPS_NOIP_CONFLICT = 4,
    CPS_NOIP_BAD_ADDRESS = 5
} CPSNoIpReasonCode;

typedef enum ScavengerState {
    SCAV_INIT = 0,
    SCAV_BOUND = 1,
    SCAV_REBIND = 2,
    SCAV_FIXED = 3
} ScavengerState;

typedef enum IpProtocol {
    IPPROTO_ICMP = 1,
    IPPROTO_TCP = 6,
    IPPROTO_UDP = 17
} IpProtocol;

typedef enum TcpFlags {
    TCP_FIN = 1,
    TCP_SYN = 2,
    TCP_RST = 4,
    TCP_PSH = 8,
    TCP_ACK = 16,
    TCP_URG = 32
} TcpFlags;

typedef enum DhcpMessageType {
    DHCP_DISCOVER = 1,
    DHCP_OFFER = 2,
    DHCP_REQUEST = 3,
    DHCP_ACK = 5,
    DHCP_RELEASE = 7
} DhcpMessageType;

typedef enum DhcpOption {
    DHCPOPT_PAD = 0,
    DHCPOPT_NETMASK = 1,
    DHCPOPT_ROUTER = 3,
    DHCPOPT_DNS = 6,
    DHCPOPT_HOST_NAME = 12,
    DHCPOPT_REQUESTED_IP = 50,
    DHCPOPT_LEASE_TIME = 51,
    DHCPOPT_MESSAGE_TYPE = 53,
    DHCPOPT_SERVER_ID = 54,
    DHCPOPT_PARAMETER_LIST = 55,
    DHCPOPT_CLIENT_ID = 61,
    DHCPOPT_END = 255
} DhcpOption;

typedef enum DnsType {
    DNS_A = 1,
    DNS_PTR = 12,
    DNS_NB = 32
} DnsType;

struct ArpEntry {
    /* 000 */ u32 ip;  /* 0 = free */
    /* 004 */ u8 mac[6];
    /* 00a */ u16 time;  /* OS tick >> 16 (1/8 s) of the last use; dropped after 0x3bd (2 min) */
};

struct ArpPacket {
    /* 000 */ u16 hardware;  /* 1 */
    /* 002 */ u16 protocol;  /* 0x0800 */
    /* 004 */ u8 hardwareLength;  /* 6 */
    /* 005 */ u8 protocolLength;  /* 4 */
    /* 006 */ u16 opcode;  /* 1 request, 2 reply */
    /* 008 */ u8 senderMac[6];
    /* 00e */ u16 senderIp[2];
    /* 012 */ u8 targetMac[6];
    /* 018 */ u16 targetIp[2];
};

struct CPSConfig {
    /* 000 */ u32 mode;  /* 0 DHCP, 1 static */
    /* 004 */ void *(*alloc)(u32 size);
    /* 008 */ void (*free)(void *p);
    /* 00c */ void (*ipCallback)(void);  /* SOCLi_SetMyIP or SOCLi_DhcpTimeout */
    /* 010 */ BOOL (*linkIsOn)(void);
    /* 014 */ u64 randSeed;  /* 0: CPS uses the tick */
    /* 01c */ void *buf;
    /* 020 */ u32 bufSize;
    /* 024 */ s32 mss;  /* mtu - 28 */
    /* 028 */ u32 requestedIp;
    /* 02c */ u32 yieldWait;
};

struct CPSRand32Context {
    /* 000 */ u64 x;
    /* 008 */ u64 mul;  /* 0x5d588b656c078965 */
    /* 010 */ u64 add;  /* 0x269ec3 */
};

struct CPSSackBlock {
    /* 000 */ u32 start;  /* 0 = entry not used */
    /* 004 */ u32 length;
    /* 008 */ u32 age;  /* higher is newer; order of the blocks in the SACK option */
};

typedef BOOL (*CPSUdpCallback)(void *data, u32 length, CPSSoc *soc);

struct CPSSoc {
    /* 000 */ OSThread *owner;  /* set by CPS_SocUse, NULL = not in use */
    /* 004 */ s32 waitReason;  /* CPSSocWait */
    /* 008 */ u8 state;  /* CPSSocState */
    /* 009 */ u8 isSsl;  /* set by CPS_SetSsl (seg50) */
    /* 00a */ u16 localPort;  /* for a ping socket: sequence number of the last request */
    /* 00c */ CPSSslConnection *ssl;
    /* 010 */ u32 stateTime;  /* OS tick >> 16 at the start of SYN_SENT / SYN_RCVD */
    /* 014 */ u32 localIp;  /* destination address of the received SYN or UDP packet */
    /* 018 */ u16 remotePort;  /* 0 = any */
    /* 01a */ u16 boundRemotePort;  /* value of CPS_SocBind, restored when a half-open connection expires */
    /* 01c */ u32 remoteIp;  /* 0 = any, 0xffffffff = broadcast */
    /* 020 */ u32 boundRemoteIp;  /* value of CPS_SocBind, restored like boundRemotePort */
    /* 024 */ u32 recvNext;  /* next sequence number expected from the peer */
    /* 028 */ u32 recvAcked;  /* recvNext as sent in the last segment */
    /* 02c */ u32 ackTime;  /* low word of the OS tick at the last segment with ACK */
    /* 030 */ u16 advertisedWindow;  /* window sent in the last segment */
    /* 032 */ u8 delayedAckCount;  /* ACKs held back since the last segment; the second one is sent */
    /* 033 */ u8 isSackPermitted;  /* peer sent TCP option 4 */
    /* 034 */ u32 sendNext;  /* own sequence number of the next segment */
    /* 038 */ u16 peerWindow;
    /* 03a */ u16 peerMss;  /* TCP option 2, 0x218 when absent */
    /* 03c */ u32 sendAcked;  /* highest acknowledge number of the peer */
    /* 040 */ u32 ackSegments;  /* ACK segments received since the write began, limits the send burst */
    /* 044 */ CPSUdpCallback udpCallback;
    /* 048 */ u32 recvBufferSize;
    /* 04c */ u8 *recvBuffer;
    /* 050 */ u32 recvLength;  /* bytes in recvBuffer */
    /* 054 */ u32 sendBufferSize;  /* set by the owner (020b856c, scavenger: 0x180) */
    /* 058 */ u8 *sendBuffer;  /* headers are built here, transport header at +0x22 */
    /* 05c */ u32 unk_5c;  /* buffer pair filled by SOCL in seg48, not used here */
    /* 060 */ u32 unk_60;
    /* 064 */ u32 lingerBufferSize;  /* set by SOCL (020b72a0), not read here */
    /* 068 */ u8 *lingerBuffer;  /* data kept for the next CPS_SocWrite or CPS_SocFlush */
    /* 06c */ u32 lingerLength;
    /* 070 */ CPSSackBlock sack[4];
};

struct DhcpMessage {
    /* 000 */ u8 op;  /* 1 request, 2 reply */
    /* 001 */ u8 hardwareType;  /* 1 */
    /* 002 */ u8 hardwareLength;  /* 6 */
    /* 003 */ u8 hops;
    /* 004 */ u16 xid[2];
    /* 008 */ u16 seconds;
    /* 00a */ u16 flags;
    /* 00c */ u16 clientIp[2];
    /* 010 */ u8 yourIp[4];
    /* 014 */ u8 serverIp[4];
    /* 018 */ u8 gatewayIp[4];
    /* 01c */ u8 clientMac[16];
    /* 02c */ u8 serverName[64];
    /* 06c */ u8 bootFile[128];
    /* 0ec */ u8 magic[4];  /* 63 82 53 63 */
    /* 0f0 */ u8 options[1];
};

struct DnsQuery {
    /* 000 */ u16 id;
    /* 002 */ u16 flags;  /* recursion desired; for type 0x20 also broadcast */
    /* 004 */ u16 questionCount;
    /* 006 */ u16 answerCount;
    /* 008 */ u16 authorityCount;
    /* 00a */ u16 additionalCount;
    /* 00c */ u8 question[0x38];  /* labels, 0, type, class */
};

struct EtherHeader {
    /* 000 */ u8 dst[6];
    /* 006 */ u8 src[6];
    /* 00c */ u16 type;  /* 0x0800 IP, 0x0806 ARP */
};

struct FragEntry {
    /* 000 */ u32 srcIp;
    /* 004 */ u16 count;  /* fragments received, 0 = free, at most 8 */
    /* 006 */ u16 id;  /* network order */
    /* 008 */ u16 totalUnits;  /* total length in units of 8 bytes, 0 until the last fragment came */
    /* 00a */ u16 totalLength;  /* bytes */
    /* 00c */ u16 start[8];  /* units of 8 bytes */
    /* 01c */ u16 end[8];
    /* 02c */ u32 time;  /* OS tick >> 16, dropped after 0xef (30 s) */
    /* 030 */ u8 *data;  /* buffer + 0xe + IP header length */
    /* 034 */ u8 *buffer;  /* 0x1000 + header + 0xe bytes from CPSiAlloc */
};

struct IcmpHeader {
    /* 000 */ u8 type;  /* 0 echo reply, 8 echo request */
    /* 001 */ u8 code;
    /* 002 */ u16 checksum;
    /* 004 */ u16 id;  /* low half of the OSThread address of the caller */
    /* 006 */ u16 sequence;
};

struct IpHeader {
    /* 000 */ u8 versionLength;  /* 0x45 */
    /* 001 */ u8 tos;
    /* 002 */ u16 length;
    /* 004 */ u16 id;
    /* 006 */ u16 fragment;  /* 0x2000 more fragments, 0x1fff offset / 8 */
    /* 008 */ u8 ttl;  /* 0x80 */
    /* 009 */ u8 protocol;  /* IpProtocol */
    /* 00a */ u16 checksum;
    /* 00c */ u16 srcIp[2];
    /* 010 */ u16 dstIp[2];
};

struct SOCInAddr {
    /* 000 */ u32 addr;  /* network order */
};

struct SOCPollFd {
    /* 000 */ SOCLSocket *fd;  /* the socket "number" is the pointer; the sources declare s32 */
    /* 004 */ s16 events;  /* SOC_POLL_*, 0xe0 is always added */
    /* 006 */ s16 revents;  /* state of SOCL_GetStatus (020b869c) and events */
};

struct TcpHeader {
    /* 000 */ u16 srcPort;
    /* 002 */ u16 dstPort;
    /* 004 */ u16 sequence[2];
    /* 008 */ u16 acknowledge[2];
    /* 00c */ u8 dataOffset;  /* high nibble: words */
    /* 00d */ u8 flags;  /* TcpFlags */
    /* 00e */ u16 window;
    /* 010 */ u16 checksum;
    /* 012 */ u16 urgent;
    /* 014 */ u16 options[2];  /* 02 04 mss, or 01 01 05 len */
    /* 018 */ u16 sack[4][4];  /* begin[2], end[2]; with SYN: 01 01 04 02 */
};

struct UdpHeader {
    /* 000 */ u16 srcPort;
    /* 002 */ u16 dstPort;
    /* 004 */ u16 length;
    /* 006 */ u16 checksum;  /* 0 = not checked */
};

struct WlanRecord {
    /* 000 */ u16 size;  /* whole record; 0 = continue at the start of the buffer */
    /* 002 */ EtherHeader ether;
    /* 010 */ u8 payload[1];
};

struct UnkLcg_020bc76c {
    u64 mul;
    u64 add;
};

struct UnkStruct_02121dd8_CPS_SocGetEport {
    u8 closed;         /* 0x00 */
    u8 abort;          /* 0x01 */
    u8 pad2[2];
    u16 mtu;           /* 0x04 */
    u16 port;          /* 0x06 */
    u16 seq;           /* 0x08 */
    u8 pada[0xe];
    s32 (*poll)(void); /* 0x18 */
    u32 server;        /* 0x1c */
    u8 pad20[0x10];
    u32 xid;           /* 0x30 */
    u32 f34;           /* 0x34 */
    u32 reqip;         /* 0x38 */
    u32 lease;         /* 0x3c */
    u32 renew;         /* 0x40 */
    u8 pad44[0xc];
    u32 ip;            /* 0x50 */
    u8 pad54[0x24];
    u64 seed;          /* 0x78 */
};

struct W41Seg {
    u32 start;
    u32 len;
    u32 age;
};

struct W41Pcb {
    u32 owner;      /* 0x00 */
    s32 state;      /* 0x04 */
    u8 type;        /* 0x08 */
    u8 pad9;
    u16 lport;      /* 0x0a */
    u8 padc[4];
    u32 iss;        /* 0x10 */
    u32 lip;        /* 0x14 */
    u16 rport;      /* 0x18 */
    u16 pad1a;
    u32 ip;         /* 0x1c */
    u32 f20;        /* 0x20 */
    u32 rcvnxt;     /* 0x24 */
    u32 f28;        /* 0x28 */
    u32 time;       /* 0x2c */
    u16 wnd;        /* 0x30 */
    u8 retry;       /* 0x32 */
    u8 sack;        /* 0x33 */
    u32 ack;        /* 0x34 */
    u16 f38;        /* 0x38 */
    u16 mss;        /* 0x3a */
    u32 sndnxt;     /* 0x3c */
    u32 f40;        /* 0x40 */
    u32 f44;        /* 0x44 */
    u32 cap;        /* 0x48 */
    u8 *buf;        /* 0x4c */
    u32 got;        /* 0x50 */
    u8 pad54[0x14];
    u8 *pend;       /* 0x68 */
    u32 pendlen;    /* 0x6c */
    W41Seg seg[3];  /* 0x70 */
};

struct W68ArpPkt {
    u16 hw;
    u16 proto;
    u16 lens;
    u16 op;
    u8 sha[6];
    u16 spa[2];
    u8 tha[6];
    u16 tpa[2];
};

struct W68UdpHdr {
    u16 sport;
    u16 dport;
    u16 len;
    u16 csum;
};

struct W68IpHdr_dispatch_udp {
    u8 pad0[0xc];
    u16 src[2];
    u16 dst[2];
};

struct UnkStruct_ArpTime {
    u16 time;
    u8 pad[10];
};

struct W68Sock12 {
    u8 pad0[0xa];
    u16 sport;
    u8 padc[0x18 - 0xc];
    u16 dport;
    u8 pad1a[2];
    u32 dst;
    u8 pad20[0x58 - 0x20];
    u8 *buf;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u32 helper_threads_priority;
extern u8 kDhcpTimeouts_network[];
extern u8 mac_broadcast[6];
extern u32 kArpIntervals_network[];
extern u8 kSnapHeader_network[];
extern u8 data_02113760[];
extern UnkStruct_02121dd8_CPS_SocGetEport wfailed;
extern u8 ip_conflict;
extern u16 ipid;
extern u16 mymss;
extern u16 eport;
extern u16 sPingSeq_network;
extern void *(*CPSiAlloc)(u32);
extern s32 (*link_is_on)(void);
extern u32 CPSDhcpServerIp;
extern u8 *wlan_buf;
extern u32 yield_wait;
extern u32 dhcp_callback;
extern u32 sDhcpXid_network;
extern void (*scavenger_callback)(void);
extern u32 offered_myip;
extern u32 lease_time;
extern u32 sDhcpRenewTime_network;
extern void (*CPSiFree)(void *);
extern s32 (*sAddressCheckCallback_network)(void);
extern u32 receiver_thread;
extern s32 scavenger_force_exit;
extern u32 wlan_buflen;
extern u32 wlan_putpnt;
extern u32 wlan_getpnt;
extern u8 CPSMyMac[6];
extern MATHRandContext32 CPSiRand32ctx;
extern UnkLcg_020bc76c data_02121e58;
extern u8 sDelayedAckAlarm_network[];
extern u8 data_02121eb6[];
extern ArpEntry arpcache[8];
extern UnkStruct_ArpTime data_02121efa[8];
extern CPSSoc scavenger_soc;
extern W41Pcb tmpsoc;
extern u8 sDelayedAckThread_network[];
extern u8 scavenger_thread[];
extern u8 tcpip_thread[];
extern u8 scavenger_sndbuf[];
extern u8 data_021222fa[];
extern u8 scavenger_rcvbuf[];
extern FragEntry fragtable[8];
extern u8 scavenger_stack[];
extern u8 tcpip_stack[];
extern u8 pool_initialized;
extern UnkStruct_02129724_DWCi_Auth_StartRequest OSi_ThreadInfo;

void CPS_SetAddressCheckCallback(s32 p0);
void reset_network_vars(u32 a);
void OS_YieldThread__(void);
void empty_func(void);
s32 default_link_is_on(void);
void CPS_Startup(CPSConfig *c);
s32 CPS_CalmDown(void);
void CPS_SetScavengerCallback(s32 p0);
void CPS_Cleanup(void);
void CPS_SetThreadPriority(s32 p0);
u32 calc_checksum_do(const u32 *p, u32 len, u32 init);
s32 invert_checksum(s32 p0);
void calc_checksum(s32 p0, s32 p1);
s32 check_tcpudpsum(s32 p0, s32 p1, s32 p2, s32 p3);
s32 ip_islocal(s32 p0);
s32 get_targetip(s32 p0);
BOOL is_broadcast(u32 addr);
s32 is_multicast(s32 p0);
BOOL ip_isme(u32 addr);
BOOL maccmp(const u16 *a, const u16 *b);
void send_packet(s32 p0, s32 p1, s32 p2, s32 p3);
void put_in_buffer(const u8 *dst, const u8 *src, const u8 *hdr, u32 len, const void *extra, u32 extralen);
void CPSi_RecvCallbackFunc(s32 a, s32 b, s32 c, s32 d);
u8 *receive_packet(u32 *outLen);
void throw_packet(void);
u8 *inq_arpcache(u32 ip);
void send_arprequest(u32 ip);
s32 arprequest(s32 a);
void reg_arprequest(const u8 *mac, u32 ip, BOOL create);
void send_ether(u8 *buf, s32 len, s32 a2, s32 a3, u32 ip, u16 type);
void send_ip_frag(u8 *pkt, int hlen, const void *data, int dlen, u32 dst, int frag);
void send_ip(u8 *pkt, u32 hlen, const u8 *data, u32 dlen, u32 dst, u8 proto);
void send_ping(s32 a0, s32 a1, CPSSoc *p);
void send_udp(const void *data, int len, W68Sock12 *s);
u32 send_tcp(void *data, u32 len, CPSSoc *t, u8 flags);
void reply_arp(u8 *p);
void dispatch_arp(W68ArpPkt *p, u32 len);
void reply_icmp(u8 *ip, u8 *icmp, s32 len);
void process_icmp_reply(u8 *ip, u8 *icmp, u32 len);
s32 valid_IP(s32 p0, s32 p1);
void dispatch_icmp(u8 *ip, u8 *icmp, u32 len);
CPSSoc *check_listener(u8 *ip, u8 *udp);
BOOL check_socket(u8 *ip, u8 *tcp, CPSSoc *c);
CPSSoc *find_socket(u8 *ip, u8 *tcp);
void parse_mss(u8 *tcp, CPSSoc *c);
s32 no_need_inq(void);
void tcp_send_handshake(CPSSoc *c, s32 flags);
void tck_send_ack(CPSSoc *c, s32 mode);
void tck_send_finack(s32 p0);
void tcp_send_rst(u8 *ip, u8 *tcp, s32 len);
void dt_syn_LISTEN(u8 *ip, u8 *tcp, CPSSoc *c);
BOOL find_specific_socket(u8 *ip, u8 *tcp, s32 len);
void dt_syn(u8 *ip, u8 *tcp, s32 len);
void dt_synack(u8 *ip, u8 *tcp, s32 len);
void sack_mark_newest(CPSSoc *c, s32 idx);
void sack_merge_blocks(W41Pcb *c);
void sack_compact_blocks(W41Pcb *c);
void sack_insert_block(W41Pcb *c, s32 idx);
void dt_ack(u8 *ip, u8 *tcp, u32 len);
void dt_fin(u8 *ip, u8 *tcp, s32 len);
void dt_rst(void);
void dispatch_tcp(u8 *ip, u8 *tcp, u32 len);
void dispatch_udp(W68IpHdr_dispatch_udp *ip, W68UdpHdr *udp, u32 len);
u8 *check_frag(u8 *ip, BOOL *done);
void dispatch_ip(u8 *p, u32 len);
void tcpip(void);
u16 CPS_SocGetEport(void);
u32 get_seqno(void);
void CPS_SocRegister(s32 p0);
void CPS_SocUnRegister(void);
void CPS_SocDatagramMode(void);
void CPS_SocBind(s32 p0, s32 p1, s32 p2);
void CPS_SocUse(void);
void CPS_SocRelease(void);
void CPS_SocDup(s32 p0);
void CPS_SetUdpCallback(s32 p0);
BOOL CPSi_TcpConnectRaw(CPSSoc *c);
s32 CPS_TcpConnect(void);
void CPSi_TcpShutdownRaw(u8 *p0);
void CPS_TcpShutdown(void);
void CPS_TcpClose(void);
u8 *udp_read_raw(u32 *out, W41Pcb *c);
u8 *CPSi_TcpReadRaw(u32 *out, CPSSoc *c);
s32 CPS_SocRead(u8 *p0);
void CPSi_SocConsumeRaw(u32 n, CPSSoc *s);
void CPS_SocConsume(s32 p0);
u32 tcp_write_do(u8 *data, u32 len, CPSSoc *c, s32 flag);
u32 tcp_write_do2(u8 *d1, u32 l1, u8 *d2, u32 l2, CPSSoc *c, s32 flag);
u32 CPSi_TcpWrite2Raw(u8 *d1, u32 l1, u8 *d2, u32 l2, CPSSoc *c);
s32 CPSi_SocWrite2(u8 *d1, u32 l1, u8 *d2, u32 l2);
u32 CPS_SocWrite(u8 *d, u32 len);
s32 CPS_SocGetLength(void);
void CPS_SocFlush(void);
BOOL check_ip_conflict(void);
void set_fixed_ip(void);
void scavenger(void);
void send_delayed_acks(void);
void delayed_ack_proc(void);
void delayed_ack_alarm(void);
u8 *dhcp_setcommon(u8 *buf, s32 type);
s32 pad_mem(s32 p0, s32 p1, s32 p2, s32 p3);
u32 dhcp_send_discover(void);
u32 dhcp_send_request(s32 renew);
s32 dhcp_analyze_response(u32 xid, s32 n);
BOOL dhcp_discover_server(void);
BOOL dhcp_request_server(u32 *out, s32 mode);
void dhcp_release_server(void);
u8 *dns_skipname(u8 *p);
s32 resolve_common(u8 *name, u32 type, u16 id, u8 *out, u32 outmax);
u32 strtol10(u8 *s, u8 **end);
BOOL rawip(u8 *s, u32 *out);
s32 resolve_sub(s32 p0, s32 p1, s32 p2);
u32 CPS_Resolve(u8 *name);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROWIFI_CPS_NETWORK_H */
