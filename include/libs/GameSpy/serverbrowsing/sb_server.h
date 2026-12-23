#ifndef LIBS_GAMESPY_SERVERBROWSING_SB_SERVER_H
#define LIBS_GAMESPY_SERVERBROWSING_SB_SERVER_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkStrs_020b29e4 UnkStrs_020b29e4;
typedef struct UnkStruct_020b2864 UnkStruct_020b2864;
typedef struct UnkStruct_020b28c4 UnkStruct_020b28c4;
typedef struct UnkStruct_020b2990 UnkStruct_020b2990;
typedef struct UnkStruct_020b29c4 UnkStruct_020b29c4;
typedef struct _SBServer _SBServer;

struct UnkStrs_020b29e4 {
    const char *s[2];
};

struct UnkStruct_020b2864 {
    u8 pad[0x18];
    u32 f18;
};

struct UnkStruct_020b29c4 {
    u8 pad[0xc];
    u16 v;
};

struct UnkStruct_020b2990 {
    u8 pad[4];
    u16 v;
};

struct UnkStruct_020b28c4 {
    u8 pad[0x18];
    u32 f18;
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkStrs_020b29e4 sInvalidKeys_sb_server;
extern char data_021135e0[];
extern char data_02113604[];
extern char data_02113608[];
extern char data_02113610[];
extern char data_02113614[];
extern char data_0211361c[];
extern char data_02113628[];
extern char data_0211365c[];
extern u8 sTokenPos_sb_server[];

void RefStringHash(u8 *p0);
void RefStringCompare(u8 *p0, u8 *p1);
void RefStringFree(u8 *p0);
void SBRefStrHash(void);
void SBRefStrHashCleanup(void);
void SBServerFree(u8 *p0);
void SBServerAddKeyValue(UnkStruct_020b2864 *c, u32 a, u32 b);
void SBServerAddIntKeyValue(void *c, const char *key, s32 v);
char *SBServerGetStringValue(UnkStruct_020b28c4 *c, const char *key, char *def);
s32 SBServerGetIntValue(void *c, const char *key, s32 def);
double SBServerGetFloatValue(void *c, const char *key, double def);
s32 SBServerGetPublicInetAddress(u8 *p0);
u16 SBServerGetPublicQueryPort(UnkStruct_020b2990 *p);
s32 SBServerGetPublicQueryPortNBO(u8 *p0);
s32 SBServerHasPrivateAddress(u8 *p0);
s32 SBServerGetPrivateInetAddress(u8 *p0);
u16 SBServerGetPrivateQueryPort(UnkStruct_020b29c4 *p);
void SBServerSetNext(u8 *p0, s32 p1);
s32 SBServerGetNext(u8 *p0);
BOOL CheckValidKey(const char *s);
char *mytok(char *s, s32 delim);
void SBServerParseKeyVals(void *c, char *s);
void SBServerParseQR2FullKeysSingle(void *r, char *buf, s32 len);
void SBServerParseQR2FullKeysSplit(_SBServer *r, char *buf, s32 len);
u32 StringHash_sb_server(const s8 *s, u32 n);
void KeyValFree(u8 *p0);
void KeyValHashKey(u8 *p0);
s32 KeyValCompareKey(const char **a, const char **b);
s32 SBServerGetPing(u8 *p0);
_SBServer *SBAllocServer(void *unused, u32 a, u16 b);
void SBServerSetFlags(u8 *p0, s32 p1);
void SBServerSetPrivateAddr(u8 *p0, s32 p1, s32 p2);
void SBServerSetICMPIP(u8 *p0, s32 p1);
void SBServerSetState(u8 *p0, s32 p1);
s32 SBServerGetState(u8 *p0);
s32 SBIsNullServer(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_SERVERBROWSING_SB_SERVER_H */
