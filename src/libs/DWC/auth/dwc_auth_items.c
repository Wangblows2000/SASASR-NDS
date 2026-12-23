#include <nitro/types.h>
#include "libs/DWC/auth/dwc_auth_items.h"
#include "libs/DWC/ac/ac_main.h"
#include "libs/DWC/aoss/aoss.h"
#include "libs/DWC/auth/dwc_http.h"
#include "libs/DWC/bm/dwc_backup.h"
#include "libs/DWC/bm/dwc_util_wifiidtool.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/wstring.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_ownerInfo.h"
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/rtc/external.h"
#include "libs/NitroWiFi/WCM/wcm_cpsif.h"

typedef struct UnkTime_02071c70 UnkTime_02071c70;

struct UnkTime_02071c70 {
    u32 hour;
    u32 minute;
    u32 second;
};

#pragma thumb on
void DWCi_Auth_GetConsoleInfo(void *a) {
    DWCWiFiInfo s;
    DWCi_BM_GetWiFiInfo((UnkStruct_02073dec *)&s);
    DWCi_Auth_MakeConsoleInfo(a, &s);
}

BOOL DWCi_Auth_MakeConsoleInfo(char *out, DWCWiFiInfo *in) {
    OSOwnerInfo owner;
    AossRc4 date;
    UnkTime_02071c70 time;
    u8 buf[8];
    u32 en;
    u8 *p;
    u8 *mac;
    u8 v;
    int i;

    MI_CpuFill8(out, 0, 0x94);
    if (in->userId != 0) {
        OS_SNPrintf(out, 0xe, data_0210c248, in->userId);
    } else {
        OS_SNPrintf(out, 0xe, data_0210c248, in->tempUserId);
    }
    OS_SNPrintf(out + 0xe, 7, data_0210c250, in->password);
    if (*(u8 *)0x02fffe0c == 0) {
        OS_Terminate();
    }
    MI_CpuCopy8((void *)0x02fffe0c, out + 0x15, 4);
    if (*(u8 *)0x02fffe10 == 0) {
        OS_Terminate();
    }
    MI_CpuCopy8((void *)0x02fffe10, out + 0x1a, 2);
    mac = buf + 2;
    out[0x1d] = '0';
    OS_GetMacAddress((s32)mac);
    for (i = 0; i < 6; i++) {
        OS_SPrintf(out + 0x1f + i * 2, data_0210c258, mac[i]);
    }
    OS_GetOwnerInfo(&owner);
    if (owner.language >= 8) {
        owner.language = 1;
    }
    OS_SNPrintf(out + 0x2c, 3, data_0210c258, owner.language);
    MI_CpuCopy8(owner.nickName, out + 0x7e, 0x14);
    OS_SNPrintf(out + 0x2f, 5, data_0210c260, owner.birthMonth, owner.birthDay);
    if (RTC_GetDateTime((u32)&date, (u32)&time)) {
        return FALSE;
    }
    OS_SNPrintf(out + 0x34, 0xd, data_0210c26c, date.i, date.j, date.state, time.hour, time.minute, time.second);
    en = OS_DisableInterrupts();
    p = WCM_GetApMacAddress();
    DC_InvalidateRange(p, 6);
    if (p == 0) {
        OS_RestoreInterrupts(en);
        return FALSE;
    }
    for (i = 0; i < 6; i++) {
        OS_SPrintf(out + 0x41 + i * 2, data_0210c258, p[i]);
    }
    v = DWC_AC_GetApType();
    if (v == 0xff || v > 0x63) {
        v = 0x63;
    }
    OS_SNPrintf(out + 0x6f, 0xe, data_0210c288, v);
    p = WCM_GetApEssid((u16 *)buf);
    DC_InvalidateRange(p, 0x20);
    if (p == 0) {
        OS_RestoreInterrupts(en);
        return FALSE;
    }
    MI_CpuCopy8(p, out + 0x4e, 0x20);
    DWC_AC_GetApSpotInfo(out + 0x72);
    OS_RestoreInterrupts(en);
    return TRUE;
}

BOOL DWCi_Auth_AddConsoleItems(void *ctx, char *in, s32 mode) {
    char buf[0x21];

    OS_SNPrintf(buf, 0x21, data_0210c298, 5, 3);
    if (((s32 (*)(void *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(ctx, data_0210c2a4, buf, strlen(buf))) {
        return FALSE;
    }
    if (((s32 (*)(void *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(ctx, data_0210c2ac, in, strlen(in))) {
        return FALSE;
    }
    if (((s32 (*)(void *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(ctx, data_0210c2b4, in + 0xe, strlen(in + 0xe))) {
        return FALSE;
    }
    if (((s32 (*)(void *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(ctx, data_0210c2bc, in + 0x41, strlen(in + 0x41))) {
        return FALSE;
    }
    if (((s32 (*)(void *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(ctx, data_0210c2c4, in + 0x6f, strlen(in + 0x6f))) {
        return FALSE;
    }
    if (((s32 (*)(void *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(ctx, data_0210c2cc, in + 0x15, strlen(in + 0x15))) {
        return FALSE;
    }
    if (((s32 (*)(void *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(ctx, data_0210c2d4, in + 0x1a, strlen(in + 0x1a))) {
        return FALSE;
    }
    if (((s32 (*)(void *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(ctx, data_0210c2dc, in + 0x1d, strlen(in + 0x1d))) {
        return FALSE;
    }
    if (((s32 (*)(void *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(ctx, data_0210c2e4, in + 0x1f, strlen(in + 0x1f))) {
        return FALSE;
    }
    if (((s32 (*)(void *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(ctx, data_0210c2ec, in + 0x2c, strlen(in + 0x2c))) {
        return FALSE;
    }
    if (((s32 (*)(void *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(ctx, data_0210c2f4, in + 0x2f, strlen(in + 0x2f))) {
        return FALSE;
    }
    if (((s32 (*)(void *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(ctx, data_0210c2fc, in + 0x34, strlen(in + 0x34))) {
        return FALSE;
    }
    if (((s32 (*)(void *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(ctx, data_0210c304, in + 0x7e, wcslen((u16 *)(in + 0x7e)) * 2)) {
        return FALSE;
    }
    if (mode == 1) {
        if (((s32 (*)(void *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(ctx, data_0210c30c, in + 0x4e, strlen(in + 0x4e))) {
            return FALSE;
        }
    }
    OS_SNPrintf(buf, 0x21, data_0210c314, 5, 3);
    if (DWC_Http_Add_HeaderItem(ctx, data_0210c32c, buf)) {
        return FALSE;
    }
    if (DWC_Http_Add_HeaderItem(ctx, data_0210c338, in + 0x15)) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset

