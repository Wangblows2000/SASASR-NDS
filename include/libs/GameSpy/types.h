#ifndef LIBS_GAMESPY_TYPES_H
#define LIBS_GAMESPY_TYPES_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/natneg/NATify.h"

typedef struct ConnectPacket ConnectPacket;
typedef struct GSIACState GSIACState;
typedef struct GT2ConnectionCallbacks GT2ConnectionCallbacks;
typedef struct NAT NAT;
typedef struct ReportPacket ReportPacket;
typedef struct SOCKADDR_IN SOCKADDR_IN;

typedef enum GT2Result {
    GT2Success = 0,
    GT2OutOfMemory = 1,
    GT2Rejected = 2,
    GT2NetworkError = 3,
    GT2AddressError = 4,
    GT2DuplicateAddress = 5,
    GT2TimedOut = 6,
    GT2NegotiationError = 7,
    GT2InvalidConnection = 8,
    GT2InvalidMessage = 9,
    GT2SendFailed = 10
} GT2Result;

struct ConnectPacket {
    /* 000 */ u8 pad_0[0xc];
    /* 00c */ u32 remoteIP;
    /* 010 */ u16 remotePort;
    /* 012 */ u8 gotyourdata;
    /* 013 */ u8 finished;  /* FINISHED_* in CONNECT; in a ping 0 while the sender still pings */
};

typedef void *GT2Connection;

struct GT2ConnectionCallbacks {
    /* 000 */ void (*connected)(GT2Connection conn, int result, u8 *message, int len);
    /* 004 */ void (*received)(GT2Connection conn, u8 *message, int len, BOOL reliable);
    /* 008 */ void (*closed)(GT2Connection conn, int reason);  /* 0 local, 1 remote, 2 / 3 communication or socket, 4 memory */
    /* 00c */ void (*ping)(GT2Connection conn, int latency);
};

typedef s32 SOCKET;

struct SOCKADDR_IN {
    /* 000 */ u8 len;  /* set to the address size by the wrappers (8) */
    /* 001 */ u8 family;  /* AF_INET */
    /* 002 */ u16 port;  /* network byte order */
    /* 004 */ u32 addr;  /* network byte order */
};

struct GSIACState {
    /* 000 */ SOCKET sock;  /* 0x00 -1: check not possible */
    /* 004 */ SOCKADDR_IN address;  /* master server, port 27900 */
    /* 00c */ u8 packet[64];  /* 09 00 00 00 00 game name 00 */
    /* 04c */ s32 packetLen;  /* name length + 6 */
    /* 050 */ u32 sendTime;  /* ms */
    /* 054 */ s32 retryCount;  /* one resend after 2000 ms */
};

struct ReportPacket {
    /* 000 */ u8 pad_0[0xc];
    /* 00c */ u8 porttype;  /* not set by the sender */
    /* 00d */ u8 clientindex;
    /* 00e */ u8 negResult;  /* 1 = success */
    /* 00f */ u8 natType[4];  /* NatType, little-endian copy */
    /* 013 */ u8 natMappingScheme[4];  /* NatMappingScheme, little-endian copy */
    /* 017 */ char gamename [50];
};

typedef void (*NatDetectionResultsFunc)(BOOL success, NAT nat);

#endif /* LIBS_GAMESPY_TYPES_H */
