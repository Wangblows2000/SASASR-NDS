#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char s[0x13];
} W60Str13_02075790;

typedef struct {
    char s[0x1e];
} W60Str1e_02075790;

extern u32 sInitState_dwc_init;
extern char gcd_gamename[];
extern u8 StatsServerHostname[];
extern W60Str13_02075790 data_0210d3b4;
extern W60Str1e_02075790 data_0210d3c8;

void DWC_SetMemFunc(u32 a, u32 b);
void OS_InitTick(void);
void OS_InitAlarm(void);
void RTC_Init(void);
void *DWC_Alloc(s32 a, u32 size);
s32 DWC_BM_Init(void);
BOOL DWC_Auth_CheckWiFiIDNeedCreate(void);
void DWCi_AUTH_MakeWiFiID(void *buf);
void DWC_Free(s32 a, void *buf, u32 c);
void DWC_Auth_SetServerType(u32 a);
void gsMemoryCallbacksSet(void *a, void *b, void *c, void *d);
char *strcpy(char *d, const char *s);
void DWCi_SetInitialized(s32 a);
void DWCi_GsMalloc(void);
void DWCi_GsRealloc(void);
void DWCi_GsFree(void);
void DWCi_GsMemalign(void);

s32 DWCi_Init(u32 a, const char *name, u32 c, u32 d, u32 e) {
    s32 r;
    void *buf;
    s32 ret;
    BOOL done;
    done = FALSE;

    DWC_SetMemFunc(d, e);
    OS_InitTick();
    OS_InitAlarm();
    RTC_Init();
    buf = DWC_Alloc(2, 0x700);
    if (buf == NULL) {
        return 4;
    }
    r = DWC_BM_Init();
    if (DWC_Auth_CheckWiFiIDNeedCreate()) {
        DWCi_AUTH_MakeWiFiID(buf);
        done = TRUE;
    }
    DWC_Free(2, buf, 0);
    ret = 2;
    if (r < 0) {
        if (!done) {
            ret = 3;
        }
    } else {
        ret = 1;
        if (!done) {
            ret = 0;
        }
    }
    DWC_Auth_SetServerType(a);
    sInitState_dwc_init = c;
    gsMemoryCallbacksSet(DWCi_GsMalloc, DWCi_GsFree, DWCi_GsRealloc, DWCi_GsMemalign);
    if (name != NULL) {
        strcpy(gcd_gamename, name);
    }
    if (a == 0) {
        { u8 *d = StatsServerHostname; const u8 *s = (const u8 *)&data_0210d3b4; u32 n = 0x13; do { *d++ = *s++; } while (--n); }
    } else {
        { u8 *d = StatsServerHostname; const u8 *s = (const u8 *)&data_0210d3c8; u32 n = 0x1e; do { *d++ = *s++; } while (--n); }
    }
    DWCi_SetInitialized(1);
    return ret;
}

#pragma thumb reset
