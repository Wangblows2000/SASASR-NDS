#ifndef LIBS_NITROSDK_MB_TYPES_H
#define LIBS_NITROSDK_MB_TYPES_H

#include <nitro/types.h>
#include "base.h"

typedef struct MBBlockInfoTable MBBlockInfoTable;
typedef struct MBCardMapping MBCardMapping;
typedef struct MBDownloadFileInfo MBDownloadFileInfo;
typedef struct MBDownloadFileInfoHeader MBDownloadFileInfoHeader;
typedef struct MBFileWork MBFileWork;
typedef struct MBGameInfo MBGameInfo;
typedef struct MBGameRegistry MBGameRegistry;
typedef struct MBSegmentInfo MBSegmentInfo;
typedef struct MBUserInfo MBUserInfo;
typedef struct MBiCacheList MBiCacheList;

struct MBUserInfo {
    /* 000 */ u8 favoriteColor : 4;  /* not read here */
    /* 000 */ u8 playerNo : 4;  /* not read here */
    /* 001 */ u8 nameLength;  /* characters in name */
    /* 002 */ u16 name[10];  /* not terminated; copied to a cleared buffer of 11 characters */
};

struct MBBlockInfoTable {
    /* 000 */ u32 segmentOffset[3];
    /* 00c */ u16 segmentFirstBlock[3];
    /* 012 */ u16 blockCount;
};

struct MBSegmentInfo {
    /* 000 */ u32 recvAddress;  /* where the download program stores it */
    /* 004 */ u32 loadAddress;  /* where it runs */
    /* 008 */ u32 size;
    /* 00c */ u32 target : 1;  /* 0 ARM9, 1 ARM7 */
};

struct MBDownloadFileInfoHeader {
    /* 000 */ u32 arm9EntryAddress;  /* ROM header +24 */
    /* 004 */ u32 arm7EntryAddress;  /* ROM header +34 */
    /* 008 */ u32 reserved;
    /* 00c */ MBSegmentInfo segments[3];  /* ROM header, ARM9, ARM7 */
};

struct MBDownloadFileInfo {
    /* 000 */ MBDownloadFileInfoHeader header;
    /* 03c */ u8 signature[0x88];
    /* 0c4 */ u8 userParam[32];
};

struct MBGameInfo {
    /* 000 */ u8 iconPalette[0x20];  /* fixed part, 000..358, sent in pieces of 62 bytes */
    /* 020 */ u8 iconChar[0x200];
    /* 220 */ MBUserInfo parent;
    /* 236 */ u8 maxPlayerNum;
    /* 237 */ u8 pad_237;
    /* 238 */ u16 gameName[48];
    /* 298 */ u16 gameIntroduction[96];
    /* 358 */ u8 nowPlayerNum;  /* changing part 1 + number of children */
    /* 359 */ u8 pad_359;
    /* 35a */ u16 nowPlayerFlag;  /* bit 0 = parent */
    /* 35c */ u16 changePlayerFlag;
    /* 35e */ MBUserInfo member[15];
    /* 4a8 */ u8 userVolatData[8];  /* MB_SetUserVolatData */
    /* 4b0 */ u16 broadcastedPlayerFlag;  /* members already sent by beacon */
    /* 4b2 */ u8 dataAttr;  /* 0 with icon, 1 without icon */
    /* 4b3 */ u8 seqNoFixed;  /* number of the registration */
    /* 4b4 */ u8 seqNoVolat;  /* raised by MB_UpdateGameInfoMember */
    /* 4b5 */ u8 fileNo;
    /* 4b6 */ u8 pad_4b6[2];
    /* 4b8 */ u32 ggid;
    /* 4bc */ struct MBGameInfo *next;
};

struct MBFileWork {
    /* 000 */ MBDownloadFileInfo downloadInfo;
    /* 0e4 */ MBGameInfo gameInfo;
    /* 5a4 */ MBBlockInfoTable blockInfo;
    /* 5b8 */ const MBGameRegistry *registry;
    /* 5bc */ u8 *segmentBuffer;
    /* 5c0 */ u16 currentBlock;
    /* 5c2 */ u16 nextBlock;  /* highest block asked for in this cycle */
    /* 5c4 */ u16 pollMask;  /* children that receive data */
    /* 5c6 */ u16 playerFlag;  /* starts with 1 = the parent */
    /* 5c8 */ u16 changedPlayerFlag;  /* sent on with the next beacon */
    /* 5ca */ u8 isActive;
    /* 5cb */ u8 pad_5cb;
    /* 5cc */ MBiCacheList *cacheList;  /* segment buffer + 1e8 */
    /* 5d0 */ MBCardMapping *cardMapping;  /* segment buffer + 258 */
};

#endif /* LIBS_NITROSDK_MB_TYPES_H */
