#include <nitro/types.h>

typedef struct {
    u8 pad00[2];
    u8 favoriteColor : 4;   /* 0x02 */
    u8 : 4;
    u8 birthMonth;          /* 0x03 */
    u8 birthDay;            /* 0x04 */
    u8 pad05;
    u16 nickName[10];       /* 0x06 */
    u8 nickNameLength;      /* 0x1a */
    u8 pad1b;
    u16 comment[26];        /* 0x1c */
    u8 commentLength;       /* 0x50 */
    u8 pad51[0x13];
    u16 language : 3;       /* 0x64 */
    u16 : 13;
} UnkStruct_02fffc80;

typedef struct {
    u8 language;            /* 0x00 */
    u8 favoriteColor;       /* 0x01 */
    u8 birthMonth;          /* 0x02 */
    u8 birthDay;            /* 0x03 */
    u16 nickName[11];       /* 0x04 */
    u16 nickNameLength;     /* 0x1a */
    u16 comment[27];        /* 0x1c */
    u16 commentLength;      /* 0x52 */
} UnkStruct_020d8578;

void MIi_CpuCopy16(const void *src, void *dst, u32 size);

#pragma thumb on

void OS_GetOwnerInfo(UnkStruct_020d8578 *info) {
    UnkStruct_02fffc80 *src = (UnkStruct_02fffc80 *)0x02fffc80;
    info->language = src->language;
    info->favoriteColor = src->favoriteColor;
    info->birthMonth = src->birthMonth;
    info->birthDay = src->birthDay;
    info->nickNameLength = src->nickNameLength;
    info->commentLength = src->commentLength;
    MIi_CpuCopy16(src->nickName, info->nickName, 0x14);
    MIi_CpuCopy16(src->comment, info->comment, 0x34);
    info->nickName[10] = 0;
    info->comment[26] = 0;
}

#pragma thumb reset
