// cc: 2.0/sp2
// bss: 0x0211ecf0-0x0211ed40
#include <nitro/types.h>
#include "base.h"

typedef struct Id8_0207a198 Id8_0207a198;
typedef struct SOCSockAddrIn SOCSockAddrIn;
typedef struct UnkStruct_0210d514_0207a198 UnkStruct_0210d514_0207a198;
typedef struct UnkStruct_0211ecf0_0207a198 UnkStruct_0211ecf0_0207a198;
typedef struct UnkStruct_0211ef44_0207a198 UnkStruct_0211ef44_0207a198;
typedef struct UnkStruct_0211f030_0207a198 UnkStruct_0211f030_0207a198;

struct SOCSockAddrIn {
    /* 000 */ u8 len;
    /* 001 */ u8 family;  /* 2 = internet */
    /* 002 */ u16 port;  /* network byte order */
    /* 004 */ u32 addr;  /* network byte order */
};

struct Id8_0207a198 {
    u8 b[8];
};

struct UnkStruct_0211ecf0_0207a198 {
    u8 f0;
    u8 pad1[0x10 - 1];
    s32 f10;
    s32 f14;
    u8 pad18[4];
    s32 f1c;
    u8 pad20[0x34 - 0x20];
    s32 f34;
    s32 f38;
    u8 pad3c[0x50 - 0x3c];
};

struct UnkStruct_0210d514_0207a198 {
    u8 pad0[0xc];
    u32 fc;
};

struct UnkStruct_0211ef44_0207a198 {
    u32 w[0x95];
};

struct UnkStruct_0211f030_0207a198 {
    u8 pad0[0x14];
    s8 f14;
};

#pragma thumb on
#pragma opt_dead_assignments off

extern UnkStruct_0210d514_0207a198 sRakuRakuConfig;
extern UnkStruct_0211ef44_0207a198 sRakuRakuReceived;
extern UnkStruct_0211f030_0207a198 data_0211f030;
extern u8 sRakuRakuSharedKey[];
extern u8 sRakuRakuPacket[];
extern u8 data_0211ed40[];
extern u8 sRakuRakuMessage[];
extern Id8_0207a198 sRakuRakuSessionKey;
extern u8 data_0211f1c8[];

/* Defined here: the target keeps two literal-pool words for this object. */
UnkStruct_0211ecf0_0207a198 sRakuRaku = {0};

void OS_Sleep(u32 ms);
s32 RakuRaku_WaitForReadyAp(void);
s32 RakuRaku_ConnectToAp(void);
void RakuRaku_NotifyStatus(void);
u32 RakuRaku_GetTimeMs(void);
s32 SOC_Socket(s32, s32, s32);
s32 SOC_Bind(s32, SOCSockAddrIn *);
s32 SOC_RecvFrom(s32, void *, s32, s32, SOCSockAddrIn *);
void SOC_Close(s32);
void RakuRaku_MakeSharedKey(void *, SOCSockAddrIn *);
BOOL RakuRaku_ParseHello(void *, void *);
s32 RakuRaku_MakeHelloReply(void *);
void RakuRaku_SendPacket(s32, SOCSockAddrIn *, void *, s32);
s32 RakuRaku_DecodePacket(void *, s32, void *, void *);
Id8_0207a198 *RakuRaku_GetFirstRecord(void *, s32 *, s32 *);
void RakuRaku_CalcMd5(void *, void *, u32);
s32 RakuRaku_MakeMessage(void *, s32, void *, s32);
s32 RakuRaku_MakePacket(void *, s32, void *, s32, void *);
s32 RakuRaku_GetWcmState(void);
s32 RakuRaku_ExportSettings(void);
BOOL RakuRaku_ParseSettings(void *);

s32 RakuRaku_RunProtocol(void)
{
    SOCSockAddrIn sa;
    SOCSockAddrIn from;
    s32 type;
    s32 len;
    u32 now;
    u32 t;
    s32 ret;
    s32 retry;
    s32 sock;
    BOOL done;
    Id8_0207a198 *id;

    sock = 0;
    ret = -5;
    t = 0;
    retry = 0;
    done = FALSE;
    sRakuRaku.f1c = 1;
    while (!done && sRakuRaku.f10 == 0) {
        OS_Sleep(500);
        switch (sRakuRaku.f1c) {
        case 1:
            ret = RakuRaku_WaitForReadyAp();
            if (ret != 1) {
                done = TRUE;
                break;
            }
            sRakuRaku.f38 = 3;
            RakuRaku_NotifyStatus();
            sRakuRaku.f1c = 2;
            break;
        case 2:
            ret = RakuRaku_ConnectToAp();
            if (ret != 1) {
                done = TRUE;
                break;
            }
            sRakuRaku.f1c = 3;
            break;
        case 3:
            sock = SOC_Socket(2, 2, 0);
            if (sock < 0) {
                ret = -2;
                done = TRUE;
                break;
            }
            __clear(&sa, sizeof(sa));
            sa.len = 8;
            sa.family = 2;
            sa.port = 0x1e6;
            sa.addr = 0;
            ret = SOC_Bind(sock, &sa);
            if (ret < 0) {
                ret = -2;
                done = TRUE;
                break;
            }
            sRakuRaku.f1c = 4;
            break;
        case 4:
            if (RakuRaku_GetTimeMs() >= sRakuRakuConfig.fc) {
                SOC_Close(sock);
                ret = -3;
                done = TRUE;
                break;
            }
            from.len = 8;
            RakuRaku_MakeSharedKey(sRakuRakuSharedKey, &from);
            if (SOC_RecvFrom(sock, sRakuRakuPacket, 0x800, 4, &from) > 0 && RakuRaku_ParseHello(sRakuRakuPacket, data_0211ed40)) {
                sRakuRakuConfig.fc = RakuRaku_GetTimeMs() + 30000;
                sRakuRaku.f1c = 5;
                sRakuRaku.f38 = 4;
                RakuRaku_NotifyStatus();
            }
            break;
        case 5:
            sRakuRaku.f14 = RakuRaku_MakeHelloReply(sRakuRakuPacket);
            RakuRaku_SendPacket(sock, &from, sRakuRakuPacket, sRakuRaku.f14);
            t = RakuRaku_GetTimeMs();
            sRakuRaku.f1c = 6;
            break;
        case 6:
            if (RakuRaku_GetTimeMs() >= sRakuRakuConfig.fc) {
                SOC_Close(sock);
                ret = -4;
                done = TRUE;
                break;
            }
            if (SOC_RecvFrom(sock, sRakuRakuPacket, 0x800, 4, &from) > 0 && RakuRaku_DecodePacket(sRakuRakuPacket, 3, sRakuRakuMessage, sRakuRakuSharedKey)) {
                id = RakuRaku_GetFirstRecord(sRakuRakuMessage, &type, &len);
                if (type == 0x101) {
                    now = RakuRaku_GetTimeMs();
                    sRakuRakuSessionKey = *id;
                    RakuRaku_CalcMd5(data_0211f1c8, &now, 4);
                    retry = 0;
                    sRakuRaku.f1c = 7;
                    sRakuRaku.f38 = 5;
                    sRakuRakuConfig.fc = -1;
                    RakuRaku_NotifyStatus();
                }
                id = 0; /* dead store: keeps this join block a separate branch target */
                break;
            }
            if (RakuRaku_GetTimeMs() >= t + 1000) {
                sRakuRaku.f1c = 5;
            }
            break;
        case 7:
            sRakuRaku.f34 = RakuRaku_MakeMessage(sRakuRakuMessage, 0x102, data_0211f1c8, 8);
            sRakuRaku.f14 = RakuRaku_MakePacket(sRakuRakuPacket, 4, sRakuRakuMessage, sRakuRaku.f34, sRakuRakuSharedKey);
            RakuRaku_SendPacket(sock, &from, sRakuRakuPacket, sRakuRaku.f14);
            t = RakuRaku_GetTimeMs();
            __clear(&sRakuRakuReceived, sizeof(sRakuRakuReceived));
            sRakuRaku.f1c = 8;
            break;
        case 8:
            if (SOC_RecvFrom(sock, sRakuRakuPacket, 0x800, 4, &from) > 0 &&
                (sRakuRaku.f34 = RakuRaku_DecodePacket(sRakuRakuPacket, 5, sRakuRakuMessage, &sRakuRakuSessionKey)) != 0 &&
                RakuRaku_ParseSettings(sRakuRakuMessage)) {
                if (data_0211f030.f14 != 0) {
                    sRakuRaku.f0 = 1;
                } else {
                    sRakuRaku.f0 = 0;
                }
                retry = 0;
                sRakuRaku.f1c = 9;
                break;
            }
            if (RakuRaku_GetTimeMs() >= t + 1000) {
                if (++retry >= 10) {
                    SOC_Close(sock);
                    ret = -2;
                    done = TRUE;
                    break;
                }
                sRakuRaku.f1c = 7;
            }
            break;
        case 9:
            sRakuRaku.f34 = RakuRaku_MakeMessage(sRakuRakuMessage, 0x301, (void *)(u32)&sRakuRaku, 1);
            sRakuRaku.f14 = RakuRaku_MakePacket(sRakuRakuPacket, 6, sRakuRakuMessage, sRakuRaku.f34, &sRakuRakuSessionKey);
            if (RakuRaku_GetWcmState() != 7) {
                t = RakuRaku_GetTimeMs() + 1000;
                retry = 10;
                sRakuRaku.f1c = 10;
                break;
            }
            RakuRaku_SendPacket(sock, &from, sRakuRakuPacket, sRakuRaku.f14);
            t = RakuRaku_GetTimeMs();
            sRakuRaku.f1c = 10;
            break;
        case 10:
            if (RakuRaku_GetTimeMs() >= t + 1000) {
                if (++retry >= 10) {
                    done = TRUE;
                    ret = RakuRaku_ExportSettings();
                    break;
                }
                sRakuRaku.f1c = 9;
            }
            break;
        }
    }
    if (sock != 0) {
        SOC_Close(sock);
    }
    if (sRakuRaku.f10 != 0) {
        ret = -8;
    }
    return ret;
}

#pragma opt_dead_assignments reset
#pragma thumb reset
