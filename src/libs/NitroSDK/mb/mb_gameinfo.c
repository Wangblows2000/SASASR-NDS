#include <nitro/types.h>
#include "libs/NitroSDK/mb/mb_gameinfo.h"
#include "libs/NitroSDK/fs/fs_file.h"
#include "libs/NitroSDK/mb/mb_wm.h"
#include "libs/NitroSDK/mb/types.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/wm/wm_etc.h"

#pragma thumb on

u16 MBi_calc_cksum(const u16 *p, s32 len) {
    u32 sum = 0;
    s32 n;
    for (n = len >> 1; n > 0; n--) {
        sum += *p++;
    }
    sum = (sum >> 16) + (sum & 0xffff);
    sum += sum >> 16;
    return (u16)(sum ^ 0xffff);
}

void MB_MakeGameInfo(u8 *work, MBGameRegistry *p, const void *user) {
    BOOL e1;
    BOOL e2;
    MIi_CpuClear16(0, work, 0x4c0);
    work[0x4b2] = 0;
    e1 = TRUE;
    if (MBi_ReadIconFile(p->iconCharPathp, work, TRUE)) {
        e1 = FALSE;
    }
    e2 = FALSE;
    if (!MBi_ReadIconFile(p->iconPalettePathp, work, FALSE)) {
        e2 = TRUE;
    }
    if ((e1 | e2) != 0) {
        work[0x4b2] = 1;
        MIi_CpuClearFast(0, work, 0x220);
    }
    *(u32 *)(work + 0x4b8) = p->ggid;
    if (user != NULL) {
        MIi_CpuCopy16(user, work + 0x220, 0x16);
    }
    work[0x236] = p->maxPlayerNum;
    {
        u32 n = MBi_GetStringLength(p->gameNamep) * 2;
        MIi_CpuCopy16(p->gameNamep, work + 0x238, (u16)n);
    }
    MIi_CpuCopy16(p->gameIntroductionp, work + 0x298, 0xc0);
    work[0x358] = 1;
    *(u16 *)(work + 0x35a) = 1;
    *(u16 *)(work + 0x4b0) = 1;
}

BOOL MBi_ReadIconFile(const void *name, u8 *dst, BOOL big) {
    FSFile file;
    u32 size = big ? 0x200 : 0x20;
    BOOL ret;
    if (big) {
        dst += 0x20;
    }
    if (name == NULL) {
        return FALSE;
    }
    FS_InitFile((UnkStruct_020cb280 *)&file);
    ret = TRUE;
    if (!FS_OpenFileEx(&file, name, 1)) {
        return FALSE;
    }
    if (size != FS_GetFileLength(&file)) {
        FS_CloseFile((s32)&file);
        return FALSE;
    }
    FS_ReadFile(&file, dst, size);
    FS_CloseFile((s32)&file);
    return ret;
}

void MB_UpdateGameInfoMember(u8 *work, const void *src, u16 mask, u16 x) {
    u8 n = 1;
    s32 i;
    MIi_CpuCopy16(src, work + 0x35e, 0x14a);
    for (i = 0; i < 15; i++) {
        if (mask & (2 << i)) {
            n++;
        }
    }
    work[0x358] = n;
    *(u16 *)(work + 0x35a) = mask | 1;
    *(u16 *)(work + 0x35c) = x;
    work[0x4b4]++;
}

int MBi_GetStringLength(const u16 *s) {
    int n = 0;
    while (*s++ != 0)
        n++;
    return n;
}

void MB_AddGameInfo(u8 *node) {
    u8 *p = (*(MbParent_w48 *)&sGameInfoList_mb_gameinfo).list;
    if (p == NULL) {
        (*(MbParent_w48 *)&sGameInfoList_mb_gameinfo).list = node;
    } else {
        while (*(u8 **)(p + 0x4bc) != NULL) {
            p = *(u8 **)(p + 0x4bc);
        }
        *(u8 **)(p + 0x4bc) = node;
    }
    *(u8 **)(node + 0x4bc) = NULL;
}

void MB_InitSendGameInfoStatus(void) {
    (*(MbParent_w48 *)&sGameInfoList_mb_gameinfo).list = NULL;
    (*(MbParent_w48 *)&sGameInfoList_mb_gameinfo).cur = NULL;
    sSendStatus_mb_gameinfo.state = 1;
    (*(MbParent_w48 *)&sGameInfoList_mb_gameinfo).f14 = 0;
    MBi_InitSendStatus();
}

void MBi_InitSendStatus(void) {
    *(u8 *)((u8 *)((u8 *)&sSendStatus_mb_gameinfo) + 0x5) = 0;
    *(u8 *)((u8 *)((u8 *)&sSendStatus_mb_gameinfo) + 0x6) = 0;
    *(u8 *)((u8 *)((u8 *)&sSendStatus_mb_gameinfo) + 0x7) = 0;
    *(u8 *)((u8 *)((u8 *)&sSendStatus_mb_gameinfo) + 0x8) = 0;
    *(u8 *)((u8 *)((u8 *)&sSendStatus_mb_gameinfo) + 0x9) = 0;
}

void MB_SendGameInfoBeacon(void *a, void *b, u32 c) {
    for (;;) {
        switch (sSendStatus_mb_gameinfo.state) {
        case 0:
        case 1:
            if (!MBi_SelectNextGameInfo()) {
                return;
            }
            break;
        case 2:
            MBi_ReadyFixedBeacon();
            break;
        case 3:
            ((void (*)(void *, void *, u32))MBi_SendFixedBeacon)(a, b, c);
            return;
        case 4:
            MBi_ReadyVolatBeacon();
            break;
        case 5:
            ((void (*)(void *, void *, u32))MBi_SendVolatBeacon)(a, b, c);
            return;
        case 6:
            break;
        }
    }
}

BOOL MBi_SelectNextGameInfo(void) {
    u8 *cur;
    if ((*(MbParent_w48 *)&sGameInfoList_mb_gameinfo).list == NULL) {
        ((void (*)(u32, void *, u32, u32, u32, u32))WM_SetGameInfo)(0, ((u8 *)&sSendBeacon_mb_gameinfo), 0x70, MBi_GetGgid(), MBi_GetTgid(), 8);
        return FALSE;
    }
    cur = (*(MbParent_w48 *)&sGameInfoList_mb_gameinfo).cur;
    if (cur == NULL || (cur = *(u8 **)(cur + 0x4bc)) == NULL) {
        cur = *(u8 *volatile *)&(*(MbParent_w48 *)&sGameInfoList_mb_gameinfo).list;
    }
    (*(MbParent_w48 *)&sGameInfoList_mb_gameinfo).cur = cur;
    MBi_InitSendStatus();
    sSendStatus_mb_gameinfo.f6 = (*(MbParent_w48 *)&sGameInfoList_mb_gameinfo).cur[0x4b4];
    sSendStatus_mb_gameinfo.state = 2;
    return TRUE;
}

void MBi_ReadyFixedBeacon(void) {
    if (*(u8 *)((u8 *)((u8 *)&sSendStatus_mb_gameinfo) + 0x4) == 2) {
        s32 t0 = *(u32 *)((u8 *)((u8 *)&sGameInfoList_mb_gameinfo) + 0x1c);
        if (*(u8 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sGameInfoList_mb_gameinfo) + 0x1c) + 0x4b2) == 0) {
            *(u8 *)((u8 *)((u8 *)&sSendStatus_mb_gameinfo) + 0x8) = 9;
            *(u32 *)((u8 *)((u8 *)&sGameInfoList_mb_gameinfo) + 0x20) = t0;
        } else {
            *(u8 *)((u8 *)((u8 *)&sSendStatus_mb_gameinfo) + 0x8) = 4;
            *(u32 *)((u8 *)((u8 *)&sGameInfoList_mb_gameinfo) + 0x20) = (t0 + 0x220);
        }
        *(u8 *)((u8 *)((u8 *)&sSendStatus_mb_gameinfo) + 0x4) = 3;
    }
}

#pragma opt_common_subs off

static inline u32 Or_020d2d00(u32 a, u32 b) { return a | b; }

void MBi_SendFixedBeacon(u32 a0, u16 a1, u8 a2) {
    u8 *end = (u8 *)sGameInfoList_mb_gameinfo.info + 0x358;
    MBGameInfo *info;
    u32 len;
    u32 rest;

    if (sGameInfoList_mb_gameinfo.cur + 0x62 <= end) {
        sSendBeacon_mb_gameinfo.len = 0x62;
    } else {
        sSendBeacon_mb_gameinfo.len = (u8)(end - sGameInfoList_mb_gameinfo.cur);
        len = sSendBeacon_mb_gameinfo.len;
        rest = 0x62;
        rest -= len;
        MIi_CpuClear16(0, data_0212958e + len, rest);
    }
    MIi_CpuCopy16(sGameInfoList_mb_gameinfo.cur, data_0212958e, sSendBeacon_mb_gameinfo.len);
    sSendBeacon_mb_gameinfo.seq = sSendStatus_mb_gameinfo.seq;
    sSendBeacon_mb_gameinfo.count = sSendStatus_mb_gameinfo.count;
    sSendBeacon_mb_gameinfo.lo = sGameInfoList_mb_gameinfo.info->dataAttr;
    info = sGameInfoList_mb_gameinfo.info;
    sSendBeacon_mb_gameinfo.f5 = info->seqNoFixed;
    sSendBeacon_mb_gameinfo.f6 = sSendStatus_mb_gameinfo.f6;
    sSendBeacon_mb_gameinfo.f0 = info->ggid;
    sSendBeacon_mb_gameinfo.hi = info->fileNo;
    sSendBeacon_mb_gameinfo.serial = sSendStatus_mb_gameinfo.serial++;
    sSendBeacon_mb_gameinfo.sum = 0;
    sSendBeacon_mb_gameinfo.sum = MBi_calc_cksum((const u16 *)data_02129588, 0x68);
    sSendStatus_mb_gameinfo.seq++;
    if (sSendStatus_mb_gameinfo.seq < sSendStatus_mb_gameinfo.count) {
        sGameInfoList_mb_gameinfo.cur += 0x62;
    } else {
        sSendStatus_mb_gameinfo.state = 4;
    }
    WM_SetGameInfo(0, &sSendBeacon_mb_gameinfo, 0x70, a0, a1, (u8)Or_020d2d00(1, 2 | a2));
}

#pragma thumb reset
#pragma opt_common_subs reset

#pragma thumb on

void MBi_ReadyVolatBeacon(void) {
    *(u16 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sGameInfoList_mb_gameinfo) + 0x1c) + 0x4b0) = 1;
    *(u8 *)((u8 *)((u8 *)&sSendStatus_mb_gameinfo) + 0x6) = *(u8 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sGameInfoList_mb_gameinfo) + 0x1c) + 0x4b4);
    *(u8 *)((u8 *)((u8 *)&sSendStatus_mb_gameinfo) + 0x4) = 5;
}

#pragma thumb reset

