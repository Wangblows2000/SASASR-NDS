#include <nitro/types.h>
#include "libs/NitroSDK/os/os_ownerInfo.h"
#include "libs/NitroSDK/mi/mi_memory.h"

#pragma thumb on

void OS_GetMacAddress(s32 p0) {
    MI_CpuCopy8((const void *)0x2fffcf4, (void *)p0, 6);
}

void OS_GetOwnerInfo(OSOwnerInfo *info) {
    NVRAMConfig *src = (NVRAMConfig *)0x02fffc80;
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

