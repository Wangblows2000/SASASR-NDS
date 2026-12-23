#include <nitro/types.h>
#include "libs/GameSpy/ghttp/ghttpCommon.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/ghttp/ghttpBuffer.h"
#include "libs/GameSpy/ghttp/ghttpProcess.h"
#include "libs/GameSpy/ghttp/types.h"
#include "libs/MSL/common/mem.h"

typedef struct UnkStruct_0210f6cc UnkStruct_0210f6cc;

struct UnkStruct_0210f6cc {
    u32 interval;
    s32 max;
};

#pragma thumb on

void ghiCreateLock(void) {
}

void ghiFreeLock(void) {
}

void ghiLock(void) {
}

void ghiUnlock(void) {
}

BOOL ghiDecryptReceivedData(GHIConnection *c) {
    s32 inLen = 0;
    s32 outLen = 0;
    s32 r;
    s32 n;
    s32 pos;
    s32 olen;
    char *src;
    char *dst;
    do {
        do {
            pos = c->decodeBuffer.pos;
            src = c->decodeBuffer.data + pos;
            inLen = c->decodeBuffer.len - pos;
            olen = c->recvBuffer.len;
            dst = c->recvBuffer.data + olen;
            outLen = c->recvBuffer.size - olen;
            r = c->encryptor.decryptFunc(c, (GHIEncryptor *)((u8 *)&c->encryptor), src, &inLen, dst, &outLen);
            if (r == 2) {
                if (!ghiResizeBuffer((u8 *)&c->recvBuffer, c->recvBuffer.sizeIncrement)) {
                    return FALSE;
                }
            } else if (r == 3) {
                return FALSE;
            }
        } while (r == 2 && outLen == 0);
        if (inLen > c->decodeBuffer.len) {
            gsDebugFormat(8, 4, 1, data_0210f6d4, inLen, c->decodeBuffer.len);
            return FALSE;
        }
        c->decodeBuffer.pos += inLen;
        c->recvBuffer.len += outLen;
    } while (outLen > 0);
    if (c->decodeBuffer.pos > 0xff) {
        n = c->decodeBuffer.len - c->decodeBuffer.pos;
        if (n == 0) {
            ghiResetBuffer(&c->decodeBuffer);
        } else {
            memmove(c->decodeBuffer.data, c->decodeBuffer.data + c->decodeBuffer.pos, n);
            c->decodeBuffer.pos = 0;
            c->decodeBuffer.len = n;
        }
    }
    return TRUE;
}

s32 ghiDoReceive(GHIConnection *o, u8 *buf, s32 *len) {
    s32 n = *len - 1;
    u32 now;
    s32 r;
    s32 err;
    if (o->throttle != 0) {
        now = current_time();
        if (now < o->lastThrottleRecv + (*(UnkStruct_0210f6cc *)ghiThrottleTimeDelay).interval) {
            return 1;
        }
        o->lastThrottleRecv = now;
        if (n >= (*(UnkStruct_0210f6cc *)ghiThrottleTimeDelay).max) {
            n = (*(UnkStruct_0210f6cc *)ghiThrottleTimeDelay).max;
        }
    }
    r = ((s32 (*)(s32, u8 *, s32, s32))recv)(o->socket, buf, n, 0);
    if (r == -1) {
        err = ((s32 (*)(s32))GOAGetLastError)(o->socket);
        if (err == -0x38) {
            o->connectionClosed = 1;
            return 2;
        }
        if (err == -6 || err == -0x1a || err == -0x4c) {
            return 1;
        }
        o->completed = 1;
        o->result = 5;
        o->socketError = err;
        o->connectionClosed = 1;
        return 3;
    }
    if (r == 0) {
        o->connectionClosed = 1;
        return 2;
    }
    buf[r] = 0;
    *len = r;
    gsDebugFormat(8, 0, 0x20, data_0210f72c, r);
    return 0;
}

s32 ghiDoSend(GHIConnection *c, const char *data, s32 len) {
    s32 rc;
    s32 e;
    if (data == 0 || len == 0) {
        return 0;
    }
    rc = ((s32 (*)(s32, const char *, s32, s32))send)(c->socket, data, len, 0);
    if (rc == -1) {
        e = ((s32 (*)(s32))GOAGetLastError)(c->socket);
        if (e == -6 || e == -26 || e == -76) {
            return 0;
        }
        c->completed = 1;
        c->result = 5;
        c->socketError = e;
        return -1;
    }
    if (c->state == 6 && c->postingState.waitPostContinue == 0) {
        c->postingState.bytesPosted += rc;
    }
    return rc;
}

s32 ghiTrySendThenBuffer(GHIConnection *c, const char *data, s32 len) {
    s32 n = 0;
    if (c->encryptor.engine != 0 && c->encryptor.sessionEstablished == 1) {
        if (!ghiEncryptDataToBuffer((UnkObj_0209ec58 *)&c->sendBuffer, data, len)) {
            return 0;
        }
        if (!ghiSendBufferedData(c)) {
            return 0;
        }
        if (c->sendBuffer.pos >= c->sendBuffer.len) {
            ghiResetBuffer(&c->sendBuffer);
            return 1;
        }
        return 2;
    }
    if (c->sendBuffer.pos >= c->sendBuffer.len) {
        n = ghiDoSend(c, data, len);
        if (n == -1) {
            return 0;
        }
        if (n == len) {
            return 1;
        }
    }
    if (!ghiAppendDataToBuffer(&c->sendBuffer, data + n, len - n)) {
        return 0;
    }
    return 2;
}

#pragma thumb reset

