#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 id;
    u64 altId;
    u16 num;
} UnkStruct_02071c70_In;

typedef struct {
    u8 language;
    u8 color;
    u8 month;
    u8 day;
    u16 nick[11];
    u16 nickLen;
    u16 comment[27];
    u16 commentLen;
} UnkOwner_02071c70;

typedef struct {
    u32 year;
    u32 month;
    u32 day;
    u32 week;
} UnkDate_02071c70;

typedef struct {
    u32 hour;
    u32 minute;
    u32 second;
} UnkTime_02071c70;

extern char data_0210c248[];
extern char data_0210c250[];
extern char data_0210c258[];
extern char data_0210c260[];
extern char data_0210c26c[];
extern char data_0210c288[];

void MI_CpuFill8(void *dst, s32 v, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
s32 OS_SNPrintf(char *dst, u32 n, const char *fmt, ...);
s32 OS_SPrintf(char *dst, const char *fmt, ...);
void OS_Terminate(void);
void OS_GetMacAddress(void *p);
void OS_GetOwnerInfo(void *p);
BOOL RTC_GetDateTime(void *date, void *time);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
u8 *WCM_GetApMacAddress(void);
u8 *WCM_GetApEssid(void *p);
void DC_InvalidateRange(void *p, u32 n);
u8 DWC_AC_GetApType(void);
void DWC_AC_GetApSpotInfo(char *p);

BOOL DWCi_Auth_MakeConsoleInfo(char *out, UnkStruct_02071c70_In *in) {
    UnkOwner_02071c70 owner;
    UnkDate_02071c70 date;
    UnkTime_02071c70 time;
    u8 buf[8];
    u32 en;
    u8 *p;
    u8 *mac;
    u8 v;
    int i;

    MI_CpuFill8(out, 0, 0x94);
    if (in->id != 0) {
        OS_SNPrintf(out, 0xe, data_0210c248, in->id);
    } else {
        OS_SNPrintf(out, 0xe, data_0210c248, in->altId);
    }
    OS_SNPrintf(out + 0xe, 7, data_0210c250, in->num);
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
    OS_GetMacAddress(mac);
    for (i = 0; i < 6; i++) {
        OS_SPrintf(out + 0x1f + i * 2, data_0210c258, mac[i]);
    }
    OS_GetOwnerInfo(&owner);
    if (owner.language >= 8) {
        owner.language = 1;
    }
    OS_SNPrintf(out + 0x2c, 3, data_0210c258, owner.language);
    MI_CpuCopy8(owner.nick, out + 0x7e, 0x14);
    OS_SNPrintf(out + 0x2f, 5, data_0210c260, owner.month, owner.day);
    if (RTC_GetDateTime(&date, &time)) {
        return FALSE;
    }
    OS_SNPrintf(out + 0x34, 0xd, data_0210c26c, date.year, date.month, date.day, time.hour, time.minute, time.second);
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
    p = WCM_GetApEssid(buf);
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

#pragma thumb reset
