#ifndef LIBS_NITROSDK_MB_MB_GAMEINFO_H
#define LIBS_NITROSDK_MB_MB_GAMEINFO_H

#include <nitro/types.h>
#include "base.h"

typedef struct MBGameInfo MBGameInfo;
typedef struct MBGameRegistry MBGameRegistry;
typedef struct MbParent_w48 MbParent_w48;
typedef struct MbUser_020d2e1c MbUser_020d2e1c;
typedef struct UnkParent_020d2d00 UnkParent_020d2d00;
typedef struct UnkPkt_020d2d00 UnkPkt_020d2d00;
typedef struct UnkState_020d2d00 UnkState_020d2d00;

struct MBGameRegistry {
    /* 000 */ const char *romFilePathp;  /* "dwc:/move/child.srl"; NULL would clone the running game */
    /* 004 */ u16 *gameNamep;  /* message 0 */
    /* 008 */ u16 *gameIntroductionp;  /* message 1 */
    /* 00c */ const char *iconCharPathp;  /* "dwc:/move/banner.char" */
    /* 010 */ const char *iconPalettePathp;  /* "dwc:/move/banner.plt" */
    /* 014 */ u32 ggid;  /* 159h */
    /* 018 */ u8 maxPlayerNum;  /* 2 */
    /* 019 */ u8 pad_19[3];
    /* 01c */ u8 userParam[0x20];  /* not set here */
};

struct MbParent_w48 {
    u8 pad0[0x14];
    u32 f14;
    u8 *list;
    u8 *cur;
};

struct UnkParent_020d2d00 {
    u8 pad0[0x1c];
    MBGameInfo *info; /* 0x1c */
    u8 *cur;                /* 0x20 */
};

struct UnkState_020d2d00 {
    u8 pad0[4];
    u8 state;   /* 0x4 */
    u8 pad5;
    u8 f6;      /* 0x6 */
    u8 seq;     /* 0x7 */
    u8 count;   /* 0x8 */
    u8 serial;  /* 0x9 */
};

struct UnkPkt_020d2d00 {
    u32 f0;      /* 0x0 */
    u8 lo : 2;   /* 0x4 */
    u8 hi : 6;
    u8 f5;       /* 0x5 */
    u8 f6;       /* 0x6 */
    u8 serial;   /* 0x7 */
    u16 sum;     /* 0x8 */
    u8 seq;      /* 0xa */
    u8 count;    /* 0xb */
    u8 len;      /* 0xc */
};

struct MbUser_020d2e1c {
    u8 flags;
    u8 pad[0x15];
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkParent_020d2d00 sGameInfoList_mb_gameinfo;
extern UnkState_020d2d00 sSendStatus_mb_gameinfo;
extern UnkPkt_020d2d00 sSendBeacon_mb_gameinfo;
extern u8 data_02129588[];
extern u8 data_0212958e[];
extern MbUser_020d2e1c data_02129590[];
extern u8 data_021295e8[];

u16 MBi_calc_cksum(const u16 *p, s32 len);
void MB_MakeGameInfo(u8 *work, MBGameRegistry *p, const void *user);
BOOL MBi_ReadIconFile(const void *name, u8 *dst, BOOL big);
void MB_UpdateGameInfoMember(u8 *work, const void *src, u16 mask, u16 x);
int MBi_GetStringLength(const u16 *s);
void MB_AddGameInfo(u8 *node);
void MB_InitSendGameInfoStatus(void);
void MBi_InitSendStatus(void);
void MB_SendGameInfoBeacon(void *a, void *b, u32 c);
BOOL MBi_SelectNextGameInfo(void);
void MBi_ReadyFixedBeacon(void);
void MBi_SendFixedBeacon(u32 a0, u16 a1, u8 a2);
void MBi_ReadyVolatBeacon(void);
void MBi_SendVolatBeacon(u32 a0, u16 a1, u8 a2);
BOOL MBi_IsMultiBootParent(u8 *p);
void MB_SetSendVolatCallback(s32 p0, s32 p1);
void MB_SetUserVolatData(u32 id, const u8 *src, u32 len);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_MB_MB_GAMEINFO_H */
