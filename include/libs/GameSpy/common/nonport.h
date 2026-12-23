#ifndef LIBS_GAMESPY_COMMON_NONPORT_H
#define LIBS_GAMESPY_COMMON_NONPORT_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroWiFi/SOC/soc.h"

typedef struct HOSTENT HOSTENT;
typedef struct NonportData NonportData;
typedef struct NonportStatics NonportStatics;
typedef struct SOCSockAddrIn SOCSockAddrIn;
typedef struct UnkStruct_02120e08 UnkStruct_02120e08;
typedef struct W33SockAddr W33SockAddr;

struct NonportData {
    /* 000 */ void (*unk_0)(void);  /* 0x00 = func_0209c664 (empty); no reader in the ROM */
    /* 004 */ u32 randomnum;  /* state of longrand, start value 1 */
    /* 008 */ const char *debugTypeStrings[5];  /* " NET" "FILE" " MEM" "STAT" "MISC" */
    /* 01c */ const char *debugLevelStrings[8];  /* "None" .. "<Hardcore>" */
    /* 03c */ const char *debugCategoryStrings[11];  /* see GSIDebugCategory */
};

typedef void *(*gsMallocCB)(u32 size);

typedef void (*gsFreeCB)(void *ptr);

typedef void *(*gsReallocCB)(void *ptr, u32 newSize);

typedef void *(*gsMemalignCB)(u32 boundary, u32 size);

struct NonportStatics {
    /* 000 */ char *aliases[1];  /* empty alias list of getlocalhost */
    /* 004 */ s32 lastSocketError;  /* (ours) set by CheckRcode, read by GOAGetLastError */
    /* 008 */ gsMallocCB mallocCB;  /* (ours) gsimalloc */
    /* 00c */ gsFreeCB freeCB;  /* gsifree */
    /* 010 */ gsReallocCB reallocCB;  /* gsirealloc */
    /* 014 */ gsMemalignCB memalignCB;  /* stored only, no reader in the ROM */
    /* 018 */ HOSTENT localhost;  /* 0x18 = sLocalHost_nonport */
    /* 028 */ u8 pad_28[0x14];
    /* 03c */ u32 localIp;  /* 0x3c = sLocalHostIp_nonport */
    /* 040 */ u8 pad_40[0x10];
    /* 050 */ u8 *addrList[2];  /* 0x50 = sLocalHostAddrList_nonport */
};

struct W33SockAddr {
    u8 len;
    u8 family;
    u8 data[6];
};

typedef void (*DbgCb)(s32 type, s32 cat, s32 level, const char *fmt, char *ap);

struct UnkStruct_02120e08 {
    DbgCb cb;
    s32 init;
};

#ifdef __cplusplus
extern "C" {
#endif

extern s8 sAlternateEncoding_nonport[];
extern s8 sDefaultEncoding_nonport[];
extern s8 sUrlSafeEncoding_nonport[];
extern u8 __lower_mapC[];
extern const u16 __ctype_mapC[];
extern u8 data_0210ef34[];
extern u8 data_0210f0dc[];
extern u8 data_0210f0e8[];
extern u8 data_0210f0f8[];
extern u8 data_0210f120[];
extern char data_0210f158[];
extern u8 data_0210f164[];
extern char data_0210f190[];
extern char data_0210f198[];
extern NonportStatics sStatics_nonport;
extern UnkStruct_02120e08 gGSIDebugInstance;
extern u8 data_02120e10[];
extern u8 data_02120e28[][5];

s32 CheckRcode(s32 p0, s32 p1);
void socket(void);
void closesocket(void);
void shutdown(void);
s32 bind(s32 s, const SOCSockAddrIn *addr, s32 len);
s32 connect(s32 s, const W33SockAddr *addr, s32 len);
void recv(void);
s32 recvfrom(s32 s, void *buf, s32 len, s32 flags, SOCSockAddrIn *from, s32 *fromlen);
void send(void);
s32 sendto(s32 s, const void *buf, s32 len, s32 flags, const SOCSockAddrIn *to, s32 tolen);
void setsockopt(void);
void getsockname(s32 p0, u8 *p1, u8 *p2);
u32 inet_addr(const char *name);
s32 GOAGetLastError(void);
s32 GSISocketSelect(s32 s, BOOL *rd, BOOL *wr, BOOL *ex);
s32 SetSockBlocking(s32 p0, s32 p1);
BOOL SetReceiveBufferSize(s32 s, s32 val);
s32 CanReceiveOnSocket(s32 sock);
s32 CanSendOnSocket(s32 sock);
HOSTENT *getlocalhost(void);
BOOL IsPrivateIP(const u32 *addr);
void gsiInitializeCriticalSection(void);
void gsiEnterCriticalSection(void);
void gsiLeaveCriticalSection(void);
u32 gsiTimeInSec(u32 *out);
s32 gsiStartResolvingThread(s32 p0, u8 *p1);
void gsiCancelResolvingThread(void);
s32 gsiGetResolvedIP(u8 *p0);
s32 goastrdup(s32 p0);
char *_strlwr(char *s);
void SocketStartUp(void);
void SocketShutDown(void);
u64 current_time(void);
u64 current_time_hires(void);
void msleep(void);
u32 nextlongrand(u32 seed);
void longrand(void);
void Util_RandSeed(s32 p0);
u32 Util_RandInt(u32 lo, u32 hi);
void QuartToTrip(const char *in, u8 *out, s32 n);
void TripToQuart(const char *in, char *out, s32 n);
void B64Decode(const s8 *src, u8 *dst, s32 len, s32 *outLen, s32 mode);
void B64Encode(const char *in, char *out, s32 len, s32 mode);
void gsiDebugCallback(void);
void gsDebugVaList(s32 type, s32 cat, s32 level, const char *fmt, char *ap);
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);
void HexEncode16(const u8 *data, char *out, u32 len);
void gsDebugBinary(s32 type, s32 cat, s32 level, const u8 *data, s32 len);
void func_0209c664(void);
void gsMemoryCallbacksSet(s32 p0, s32 p1, s32 p2, s32 p3);
void gsimalloc(s32 p0);
void gsirealloc(s32 p0, s32 p1);
void gsifree(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_COMMON_NONPORT_H */
