#include <nitro/types.h>
#include <w32/tab61c.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u8 *unk4;
    u32 unk8;
    u32 unkC;
} UnkStruct_021205fc;

extern s32 sMatchTuning_dwc_match;
extern UnkStruct_021205fc sMatchState_dwc_match;
extern char data_0210ec30[];
extern char data_0210ec3c[];
extern char data_0210ec44[];
extern char data_0210ec4c[];
extern char data_0210ec74[];
extern char data_0210ec80[];

u8 *DWCi_GetMatchCnt(void);
s32 DWCi_GetMathRand32(s32);
s32 DWCi_GetDefaultMatchFilter(char *, u32, u8, u8, u8);
s32 OS_SNPrintf(char *, u32, const char *, ...);
void ServerBrowserClear(u32);
s32 ServerBrowserLimitUpdate(u32, s32, s32, u8 *, s32, char *, s32);
u64 OS_GetTick(void);

/* volatile: keeps the stacked 5th argument of DWCi_GetDefaultMatchFilter between the loads */
#define F64(o) (*(u64 *)(DWCi_GetMatchCnt() + (o)))
#define F32(o) (*(volatile u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(volatile u8 *)(DWCi_GetMatchCnt() + (o)))

s32 DWCi_UpdateServerBrowserAsync(u32 a0) {
    char str[0x100];
    u8 buf[0xcc];
    s32 n;
    s32 flag;
    s32 i;
    s32 ret;
    u8 mode;
    s32 len;

    n = 6;
    buf[0] = 8;
    buf[1] = 10;
    buf[2] = 0x32;
    buf[3] = 0x33;
    buf[4] = 0x34;
    buf[5] = 0x35;
    buf[6] = 0x36;
    buf[7] = 0x37;
    buf[8] = 0x38;
    flag = 1;
    n += 3;
    if (F8(0x15) == 0 || F8(0x15) == 1) {
        for (i = 0; i < 0x9a; i++) {
            u8 c = sGameMatchKeys_dwc_match[i].unk0;
            if (c != 0) {
                buf[n] = c;
                n++;
            }
        }
    }
    switch ((s32)F32(0x61c)) {
    case 2:
        if (sMatchTuning_dwc_match == -2) {
            mode = F8(0x7a8) == 1 ? 2 : 3;
            F8(0x7a8) = 0;
        } else if (sMatchTuning_dwc_match == -1) {
            mode = F8(0x7a8) != 0 ? 2 : 0;
            F8(0x7a8) ^= 1;
        } else {
            mode = DWCi_GetMathRand32(100) < sMatchTuning_dwc_match ? 2 : 0;
        }
        len = DWCi_GetDefaultMatchFilter(str, F32(0x678), F8(0x17), F8(0x15), mode);
        if (sMatchState_dwc_match.unkC != 0) {
            OS_SNPrintf(str + len, 0x100 - len, data_0210ec30, sMatchState_dwc_match.unkC);
            str[0xff] = 0;
        }
        F32(0x7ac)++;
        break;
    case 3:
    case 4:
    case 0x16:
        OS_SNPrintf(str, 0x100, data_0210ec3c, data_0210ec44, a0);
        F32(0x67c) = a0;
        break;
    case 9:
    case 10:
    case 11:
        OS_SNPrintf(str, 0x100, data_0210ec3c, data_0210ec44, a0);
        flag = 0;
        break;
    case 12:
        OS_SNPrintf(str, 0x100, data_0210ec4c, data_0210ec74, F32(0x790), data_0210ec80, 2,
                      data_0210ec44, F32(0x678));
        break;
    }
    ServerBrowserClear(F32(0x5e0));
    for (i = 0; i < 1; i++) {
        ret = ServerBrowserLimitUpdate(F32(0x5e0), flag, 0, buf, n, str, 6);
        if (ret == 0 || ret != 2) {
            break;
        }
    }
    if (ret == 0) {
        u64 t = OS_GetTick();
        F64(0x5f0) = t + 0xefb5f7;
    }
    return ret;
}

#pragma thumb reset
