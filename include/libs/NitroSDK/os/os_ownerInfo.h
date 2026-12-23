#ifndef LIBS_NITROSDK_OS_OS_OWNERINFO_H
#define LIBS_NITROSDK_OS_OS_OWNERINFO_H

#include <nitro/types.h>
#include "base.h"

typedef struct NVRAMConfig NVRAMConfig;
typedef struct OSOwnerInfo OSOwnerInfo;

struct NVRAMConfig {
    /* 000 */ u8 unk_0[2];
    /* 002 */ u8 favoriteColor : 4;
    /* 002 */ u8 unk_2_4 : 4;
    /* 003 */ u8 birthMonth;
    /* 004 */ u8 birthDay;
    /* 005 */ u8 unk_5;
    /* 006 */ u16 nickName[10];
    /* 01a */ u8 nickNameLength;
    /* 01b */ u8 unk_1b;
    /* 01c */ u16 comment[26];
    /* 050 */ u8 commentLength;
    /* 051 */ u8 unk_51[0x13];
    /* 064 */ u16 language : 3;
    /* 064 */ u16 unk_64_3 : 13;
    /* 066 */ u8 unk_66[0xe];
};

struct OSOwnerInfo {
    /* 000 */ u8 language;
    /* 001 */ u8 favoriteColor;
    /* 002 */ u8 birthMonth;
    /* 003 */ u8 birthDay;
    /* 004 */ u16 nickName[11];  /* shown on the screen */
    /* 01a */ u16 nickNameLength;
    /* 01c */ u16 comment[27];
    /* 052 */ u16 commentLength;
};

#ifdef __cplusplus
extern "C" {
#endif

void OS_GetMacAddress(s32 p0);
void OS_GetOwnerInfo(OSOwnerInfo *info);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_OWNERINFO_H */
