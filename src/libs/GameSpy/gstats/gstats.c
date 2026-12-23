#include <nitro/types.h>
#include "libs/GameSpy/gstats/gstats.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/MSL/common/mem.h"

#pragma thumb on

void CloseStatsConnection(void) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sXcodeKey_gstats) + 0x4);
    if (t0 != -1) {
        ((s32 (*)())shutdown)(t0, 2);
        ((s32 (*)())closesocket)(*(u32 *)((u8 *)((u8 *)&sXcodeKey_gstats) + 0x4));
    }
    *(u32 *)((u8 *)((u8 *)&sXcodeKey_gstats) + 0x4) = -1;
    ((s32 (*)())ClosePendingCallbacks)(((u8 *)&sXcodeKey_gstats), -1);
    s32 t1 = *(u32 *)((u8 *)((u8 *)&sState_gstats) + 0x28);
    if (t1 != 0) {
        gsifree(t1);
        *(u32 *)((u8 *)((u8 *)&sState_gstats) + 0x28) = 0;
        *(u32 *)((u8 *)((u8 *)&sState_gstats) + 0x18) = 0;
        *(u32 *)((u8 *)((u8 *)&sState_gstats) + 0x8) = 0;
    }
}

s32 IsStatsConnected(void) {
    if (*(u32 *)((u8 *)((u8 *)&sXcodeKey_gstats) + 0x4) != -1) {
        return 1;
    }
    return 0;
}

BOOL PersistThink(void) {
    s32 n;
    s32 k;
    s32 sock;
    s32 cap;
    Conn_020ac2bc *c = &sXcodeKey_gstats;
    sock = c->sock;
    if (sock == -1)
        return FALSE;
    if (sState_gstats.initState != 5)
        return FALSE;
    if (((BOOL (*)(s32))SocketReadable)(sock)) {
        do {
            if (sState_gstats.rcvMax - sState_gstats.rcvLen < 0x80) {
                if (sState_gstats.rcvMax < 0x100)
                    sState_gstats.rcvMax = cap = 0x100;
                else
                    cap = sState_gstats.rcvMax = sState_gstats.rcvMax * 2;
                sState_gstats.rcvBuffer = ((void * (*)(void *, u32))gsirealloc)(sState_gstats.rcvBuffer, cap + 1);
                if (sState_gstats.rcvBuffer == 0)
                    return FALSE;
            }
            n = ((s32 (*)(s32, void *, s32, s32))recv)(c->sock, sState_gstats.rcvBuffer + sState_gstats.rcvLen,
                              sState_gstats.rcvMax - sState_gstats.rcvLen, 0);
            if (n <= 0) {
                CloseStatsConnection();
                return FALSE;
            }
            sState_gstats.rcvLen += n;
            sState_gstats.rcvBuffer[sState_gstats.rcvLen] = 0;
            k = ProcessInBuffer(sState_gstats.rcvBuffer, sState_gstats.rcvLen);
            if (k == sState_gstats.rcvLen) {
                sState_gstats.rcvLen = 0;
            } else {
                memmove(sState_gstats.rcvBuffer, sState_gstats.rcvBuffer + k, sState_gstats.rcvLen - k);
                sState_gstats.rcvLen -= k;
            }
        } while (((BOOL (*)(s32))SocketReadable)(c->sock));
    }
    if (sXcodeKey_gstats.sock == -1)
        return FALSE;
    return TRUE;
}

void xcode_buf(char *buf, s32 len) {
    s32 i = 0;
    char *k = (*(char * *)&sXcodeKey_gstats);
    for (; i < len; i++) {
        buf[i] ^= *k;
        k++;
        if (*k == 0) {
            k = (*(char * *)&sXcodeKey_gstats);
        }
    }
}

#pragma thumb reset

