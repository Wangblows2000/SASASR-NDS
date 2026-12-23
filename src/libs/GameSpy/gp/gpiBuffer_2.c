#include <nitro/types.h>
#include "libs/GameSpy/gp/gpiBuffer.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/common/gsUdpEngine.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/gp/gpiPeer.h"
#include "libs/GameSpy/gp/gpiUtility.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/strtoul.h"

typedef struct Buf_020a5910 Buf_020a5910;

struct Buf_020a5910 {
    char *data;
    s32 cap;
    s32 len;
};

#pragma thumb on

s32 func_020a590c(void) {
    return 0;
}

int gpiSendOrBufferStringLenToPeer(u8 **p, GPIPeer *c, const char *src, s32 n) {
    u8 *o = *p;
    s32 done = 0;
    int r;
    if (n == 0)
        return 0;
    if ((*(Buf_020a5910 *)&c->outputBuffer).len - c->outputBuffer.pos == 0 && !ArrayLength((u8 *)c->messages)) {
        if (n <= ((u16 (*)(u32, u16))gsUdpEngineGetPeerOutBufferFreeSpace)(c->ip, c->port) - 0x17) {
            gsUdpEngineSendMessage(c->ip, c->port, o + 0x220, src, n, 1);
            done = n;
            n = 0;
        } else {
            u16 avail = ((u16 (*)(u32, u16))gsUdpEngineGetPeerOutBufferFreeSpace)(c->ip, c->port);
            if (avail > 0x17) {
                done = avail - 0x17;
                gsUdpEngineSendMessage(c->ip, c->port, o + 0x220, src, done, 1);
                n -= done;
            }
        }
    }
    if (n != 0) {
        r = gpiAppendStringToBufferLen(p, (GPIMessage *)&(*(Buf_020a5910 *)&c->outputBuffer), src + done, n);
        if (r != 0)
            return r;
    }
    return 0;
}

void gpiSendOrBufferString(s32 p0, s32 p1, s32 p2) {
    s32 t0 = strlen((const char *)p2);
    gpiSendOrBufferStringLenToPeer((u8 **)p0, (GPIPeer *)p1, (const char *)p2, t0);
}

int gpiRecvToBuffer(u8 **p, s32 sock, GPIBuffer *b, s32 *outTotal, s32 *outClosed, const char *tag) {
    char *data;
    s32 cap;
    s32 len;
    s32 total;
    s32 closed;
    s32 n;
    s32 e;
    char *tmp;
    data = b->buffer;
    len = b->len;
    cap = b->size;
    total = 0;
    closed = 0;
    do {
        if (len + 0x800 > cap) {
            cap = len + 0x800;
            data = ((void * (*)(void *, u32))gsirealloc)(data, cap + 1);
            if (data == 0) {
                gpiSetErrorString((u8 *)p, (s32)data_02110338);
                return 1;
            }
            b->size = cap;
            b->buffer = data;
        }
        n = ((s32 (*)(s32, void *, s32, s32))recv)(sock, data + len, cap - len, 0);
        if (n == -1) {
            e = ((s32 (*)(s32))GOAGetLastError)(sock);
            if (e != -6 && e != -26 && e != -76) {
                gpiSetErrorString((u8 *)p, (s32)data_021103ac);
                return 3;
            }
        } else if (n == 0) {
            closed = 1;
            gsDebugFormat(1, 0, 0x10, data_021103d8, tag);
        } else {
            tmp = ((void * (*)(u32))gsimalloc)(n + 1);
            memcpy(tmp, data + len, n);
            tmp[n] = 0;
            gsDebugFormat(1, 0, 0x20, data_021103fc, sSendRecvCount_gpiBuffer[1]++, tag, tmp);
            gsifree((s32)tmp);
            len += n;
            total += n;
        }
        data[len] = 0;
    } while (n >= 0 && closed == 0 && total < 0x20000);
    if (total != 0)
        gsDebugFormat(1, 0, 0x20, data_02110410, tag, total);
    b->buffer = data;
    b->len = len;
    b->size = cap;
    *outTotal = total;
    *outClosed = closed;
    return 0;
}

int gpiSendFromBuffer(void *p, void *a1, GPIBuffer *b, s32 *out, BOOL shift, void *x) {
    char *d = b->buffer;
    s32 len = b->len;
    s32 pos = b->pos;
    s32 done;
    s32 rem;
    s32 a;
    s32 used;
    int r;
    rem = len - pos;
    done = 0;
    if (rem == 0)
        return done;
    do {
        r = gpiSendData(p, (s32)a1, d + (pos + done), rem, &a, &used, x);
        if (r != 0)
            return r;
        if (used != 0) {
            done += used;
            rem -= used;
        }
    } while (used != 0 && rem != 0);
    if (shift) {
        if (done > 0) {
            memmove(d, d + done, rem + 1);
            len -= done;
        }
    } else {
        pos += done;
    }
    b->pos = pos;
    b->len = len;
    if (out != 0)
        *out = a;
    return 0;
}

int gpiSendBufferToPeer(u8 **p, u32 a1, u16 a2, GPIBuffer *b, s32 *out, BOOL compact) {
    s32 st;
    u8 *o;
    s32 remain;
    char *data;
    s32 pos;
    s32 len;
    s32 sent;
    s32 done;
    u32 n;
    o = *p;
    data = b->buffer;
    sent = 0;
    done = 0;
    len = b->len;
    pos = b->pos;
    remain = len - pos;
    if (remain == 0)
        return sent;
    if (remain <= gsUdpEngineGetPeerOutBufferFreeSpace(a1, a2) - 0x17) {
        gsUdpEngineSendMessage(a1, a2, o + 0x220, data + pos, remain, 1);
        done = remain;
        remain = 0;
    } else {
        do {
            n = gsUdpEngineGetPeerOutBufferFreeSpace(a1, a2) - 0x17;
            if (n <= 0x17)
                break;
            if (gsUdpEngineSendMessage(a1, a2, o + 0x220, data + (pos + done), n, 1) == 8)
                break;
            done += n;
            remain -= n;
        } while (remain != 0);
    }
    if (compact) {
        if (done != 0) {
            memmove(data, data + done, remain + 1);
            len -= done;
        }
    } else {
        pos += done;
    }
    b->len = len;
    b->pos = pos;
    gsUdpEngineGetPeerState(a1, a2, &st);
    if (st == 3)
        *out = 1;
    else
        *out = 0;
    return 0;
}

int gpiReadMessageFromBuffer(void *p, GPIBuffer *b, char **body, s32 *code, s32 *size) {
    char tmp[16];
    char *nl;
    s32 v;
    s32 i;
    *body = 0;
    if (b->len < 5)
        return 0;
    nl = strchr(b->buffer, '\n');
    if (nl != 0) {
        if (strncmp(nl - 5, data_02110424, 5) != 0)
            return 3;
        *nl = 0;
        if (!gpiValueForKey(b->buffer, data_0211042c, tmp, 16))
            return 3;
        *code = ((int (*)(const char *))atoi)(tmp);
        if (!gpiValueForKey(b->buffer, data_02110430, tmp, 16))
            return 3;
        v = ((int (*)(const char *))atoi)(tmp);
        i = v + 1;
        if (b->len > i + (nl - b->buffer)) {
            if (nl[i] != 0)
                return 3;
            *body = nl + 1;
            *size = v;
            b->pos = i + (nl - b->buffer) + 1;
        } else {
            *nl = '\n';
        }
    }
    return 0;
}

int gpiClipBufferToPosition(void *p, GPIBuffer *b) {
    s32 n;
    if (b == 0 || b->buffer == 0 || (n = b->pos) == 0)
        return 0;
    if ((b->len -= n) != 0)
        memmove(b->buffer, b->buffer + n, b->len);
    b->buffer[b->len] = 0;
    b->pos = 0;
    return 0;
}

#pragma thumb reset

