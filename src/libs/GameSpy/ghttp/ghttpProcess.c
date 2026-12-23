#include <nitro/types.h>
#include "libs/GameSpy/ghttp/ghttpProcess.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/ghttp/ghttpBuffer.h"
#include "libs/GameSpy/ghttp/ghttpCallbacks.h"
#include "libs/GameSpy/ghttp/ghttpCommon.h"
#include "libs/GameSpy/ghttp/ghttpEncryption.h"
#include "libs/GameSpy/ghttp/ghttpMain.h"
#include "libs/GameSpy/ghttp/ghttpPost.h"
#include "libs/GameSpy/ghttp/types.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/strtoul.h"
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/NitroSDK/std/std_sscanf.h"

#pragma thumb on

BOOL ghiParseURL(GHIConnection *u) {
    char *p;
    u32 n;
    s8 c;
    char *q;
    BOOL r;
    if (u == 0)
        return FALSE;
    p = u->URL;
    if (p == 0)
        return FALSE;
    if (strncmp(p, data_0210fc18, 7) == 0) {
        u->protocol = 0;
        p += 7;
    } else if (strncmp(p, data_0210fc20, 8) == 0) {
        u->protocol = 1;
        p += 8;
    } else {
        return FALSE;
    }
    n = strcspn(p, data_0210fc2c);
    c = p[n];
    p[n] = 0;
    u->serverAddress = (char *)goastrdup((s32)p);
    if (u->serverAddress == 0)
        return FALSE;
    p[n] = c;
    p += n;
    if (*p == ':') {
        p++;
        u->serverPort = ((int (*)(const char *))atoi)(p);
        if (*(volatile u16 *)&u->serverPort == 0)
            return FALSE;
        do {
            p++;
        } while (*p != 0 && *p != '/');
    } else {
        u->serverPort = (u->protocol == 1) ? 443 : 80;
    }
    if (*p == 0)
        p = data_0210fc30;
    p = (char *)goastrdup((s32)p);
    u->requestPath = p;
    while ((q = strchr(p, ' ')) != 0) {
        *q = '+';
        p = u->requestPath;
    }
    r = FALSE;
    if (p != 0)
        r = TRUE;
    return r;
}

void ghiDoSocketInit(GHIConnection *c) {
    gsDebugFormat(8, 3, 0x10, data_0210fc34);
    ghiCallProgressCallback((u8 *)c, 0, 0);
    SocketStartUp();
    if (!ghiParseURL(c)) {
        c->completed = 1;
        c->result = 3;
        return;
    }
    if (c->protocol == 1 && c->encryptor.engine == 0) {
        ghttpSetRequestEncryptionEngine(c->request, 1);
        gsDebugFormat(8, 0, 2, data_0210fc4c);
    } else if (c->protocol != 1 && c->encryptor.engine != 0) {
        ghttpSetRequestEncryptionEngine(c->request, 0);
        gsDebugFormat(8, 0, 2, data_0210fc94);
    }
    c->state = 1;
    ghiCallProgressCallback((u8 *)c, 0, 0);
}

void ghiDoHostLookup(GHIConnection *c) {
    char *host;
    if (c->handle != 0) {
        c->state = 2;
        ghiCallProgressCallback((u8 *)c, 0, 0);
        return;
    }
    gsDebugFormat(8, 3, 0x10, data_0210fcd4);
    host = c->proxyOverrideServer;
    if (host == 0) {
        host = (char *)ghiProxyAddress;
        if (host == 0) {
            host = c->serverAddress;
        }
    }
    c->serverIP = inet_addr(host);
    if (c->serverIP == (u32)-1 && gsiStartResolvingThread((s32)host, (u8 *)&c->handle) == -1) {
        gsDebugFormat(8, 3, 1, data_0210fce4);
        c->handle = 0;
        c->completed = 1;
        c->result = 4;
        return;
    }
    if (c->serverIP == (u32)-1) {
        c->state = 2;
        ghiCallProgressCallback((u8 *)c, 0, 0);
        return;
    }
    c->state = 3;
    ghiCallProgressCallback((u8 *)c, 0, 0);
}

void ghiDoLookupPending(GHIConnection *c) {
    c->serverIP = gsiGetResolvedIP((u8 *)(s32)c->handle);
    if (c->serverIP == (u32)-1) {
        gsDebugFormat(8, 3, 1, data_0210fcfc);
        c->handle = 0;
        c->completed = 1;
        c->result = 4;
        return;
    }
    if (c->serverIP == 0) {
        c->state = 2;
        ghiCallProgressCallback((u8 *)c, 0, 0);
        return;
    }
    c->handle = 0;
    gsDebugFormat(8, 3, 0x10, data_0210fd18);
    c->state = 3;
    ghiCallProgressCallback((u8 *)c, 0, 0);
}

#pragma thumb reset

/* HTTP connection object (same object as w34 W34HConn/W34GConn) */

#pragma thumb on

static inline u16 H(u16 port) { return (u16)(((port >> 8) & 0xff) | ((port << 8) & 0xff00)); }
void ghiDoConnecting(GHIConnection *c) {
    s32 rc;
    gsDebugFormat(8, 3, 0x10, data_0210fd30);
    if (c->socket == -1) {
        c->socket = ((s32 (*)(s32, s32, s32))socket)(2, 1, 0);
        if (c->socket == -1) {
            c->completed = 1;
            c->result = 5;
            c->socketError = ((s32 (*)(s32))GOAGetLastError)(c->socket);
            return;
        }
        if (SetSockBlocking(c->socket, 0) == 0) {
            c->completed = 1;
            c->result = 5;
            c->socketError = ((s32 (*)(s32))GOAGetLastError)(c->socket);
            return;
        }
        if (c->throttle != 0)
            SetReceiveBufferSize(c->socket, ghiThrottleBufferSize);
        W66SockAddrIn addr = {0};
        addr.family = 2;
        if (c->proxyOverrideServer != 0)
            addr.port = H(c->proxyOverridePort);
        else if (ghiProxyAddress != 0)
            addr.port = H(ghiProxyPort);
        else
            addr.port = H(c->serverPort);
        addr.addr = c->serverIP;
        if (connect(c->socket, (const W33SockAddr *)&addr, 8) == -1) {
            rc = ((s32 (*)(s32))GOAGetLastError)(c->socket);
            if (rc != -6 && rc != -26 && rc != -76) {
                c->completed = 1;
                c->result = 6;
                c->socketError = rc;
                return;
            }
        }
    }
    {
    s32 wr;
    s32 ex;
    rc = GSISocketSelect(c->socket, 0, (BOOL *)&wr, (BOOL *)&ex);
    if (rc == -1 || (rc == 1 && ex != 0)) {
        c->completed = 1;
        c->result = 6;
        if (rc == -1)
            c->socketError = ((s32 (*)(s32))GOAGetLastError)(c->socket);
        else
            c->socketError = 0;
        return;
    }
    if (rc == 1 && wr != 0) {
        c->state = (c->encryptor.engine == 0) ? 5 : 4;
        ghiCallProgressCallback((u8 *)c, 0, 0);
    }
    }
}

#pragma thumb reset

/* HTTP connection object (same object as w34 W34HConn/W34GConn) */

#pragma thumb on

void ghiDoSecuringSession(GHIConnection *c) {
    char buf[0x401];
    s32 len;
    s32 rc;
    if (c->encryptor.initialized == 0) {
        gsDebugFormat(8, 3, 0x10, data_0210fd3c);
        if (c->encryptor.initFunc(c, (GHIEncryptor *)((u8 *)&c->encryptor)) == 3) {
            c->completed = 1;
            c->result = 0x11;
            return;
        }
    }
    if (c->sendBuffer.pos < c->sendBuffer.len) {
        if (ghiSendBufferedData(c) == 0)
            return;
        if (c->sendBuffer.pos < c->sendBuffer.len)
            return;
        ghiResetBuffer(&c->sendBuffer);
    }
    len = 0x401;
    rc = ghiDoReceive(c, buf, &len);
    if (rc == 2 || rc == 3) {
        c->completed = 1;
        c->result = 0x11;
        return;
    }
    if (rc != 0)
        return;
    if (ghiAppendDataToBuffer(&c->decodeBuffer, buf, len) == 0)
        return;
    if (ghiDecryptReceivedData(c) == 0) {
        c->completed = 1;
        c->result = 0x11;
        return;
    }
    if (c->encryptor.sessionEstablished != 0) {
        c->state = 5;
        ghiCallProgressCallback((u8 *)c, 0, 0);
    }
}

#pragma thumb reset

/* HTTP request object (same object as W66Conn), wider field view */

#pragma thumb on

void ghiDoSendingRequest(GHIConnection *c) {
    char tmp[16];
    GHIBuffer *b;
    const char *m;

    gsDebugFormat(8, 3, 16, data_0210fd50);
    if (c->sendBuffer.len == 0) {
        if (c->encryptor.engine == 0) {
            b = &c->sendBuffer;
        } else {
            b = &c->encodeBuffer;
        }
        if (c->post != NULL && c->postingState.completed == 0) {
            m = data_0210fd64;
        } else if (c->type == 3) {
            m = data_0210fd6c;
        } else {
            m = data_0210fd74;
        }
        ghiAppendDataToBuffer(b, m, 0);
        if (c->proxyOverrideServer != NULL || ghiProxyAddress != 0) {
            ghiAppendDataToBuffer(b, c->URL, 0);
        } else {
            ghiAppendDataToBuffer(b, c->requestPath, 0);
        }
        ghiAppendDataToBuffer(b, data_0210fd7c, 0);
        if (c->serverPort == 80) {
            ghiAppendHeaderToBuffer(b, data_0210fd88, c->serverAddress);
        } else {
            ghiAppendDataToBuffer(b, data_0210fd90, 0);
            ghiAppendDataToBuffer(b, c->serverAddress, 0);
            ghiAppendCharToBuffer(b, ':');
            ghiAppendIntToBuffer(b, c->serverPort);
            ghiAppendDataToBuffer(b, data_0210fd98, 2);
        }
        if (c->sendHeaders == NULL || strstr(c->sendHeaders, data_0210fd9c) == NULL) {
            ghiAppendHeaderToBuffer(b, data_0210fd9c, data_0210fda8);
        }
        if (c->persistConnection != 0) {
            ghiAppendHeaderToBuffer(b, data_0210fdb8, data_0210fdc4);
        } else {
            ghiAppendHeaderToBuffer(b, data_0210fdb8, data_0210fdd0);
        }
        if (c->post != NULL && c->postingState.completed == 0) {
            OS_SPrintf(tmp, data_0210fdd8, c->postingState.totalBytes);
            ghiAppendHeaderToBuffer(b, data_0210fddc, tmp);
            ghiAppendHeaderToBuffer(b, data_0210fdec, (const char *)ghiPostGetContentType((s32)c));
        }
        if (c->sendHeaders != NULL) {
            ghiAppendDataToBuffer(b, c->sendHeaders, 0);
        }
        ghiAppendDataToBuffer(b, data_0210fd98, 2);
        if (c->encryptor.engine != 0) {
            if (!ghiEncryptDataToBuffer((UnkObj_0209ec58 *)&c->sendBuffer, b->data, b->len)) {
                c->completed = 1;
                c->result = 0x11;
                return;
            }
            ghiResetBuffer(b);
        }
    }
    if (ghiSendBufferedData(c) && c->sendBuffer.pos >= c->sendBuffer.len) {
        ghiResetBuffer(&c->sendBuffer);
        if (c->post != NULL && c->postingState.completed == 0) {
            c->state = 6;
        } else {
            c->state = 7;
        }
        ghiCallProgressCallback((u8 *)c, 0, 0);
    }
}

void ghiDoPosting(GHIConnection *c) {
    s32 old;
    s32 rc;
    s32 rd;
    gsDebugFormat(8, 3, 0x10, data_0210fdfc);
    old = c->postingState.bytesPosted;
    rc = ghiPostDoPosting(c);
    if (rc == 0) {
        rd = 0;
        ghiPostCleanupState(c);
        if (GSISocketSelect(c->socket, (BOOL *)&rd, 0, 0) == 1 && rd != 0) {
            c->state = 8;
            ghiCallProgressCallback((u8 *)c, 0, 0);
        }
        return;
    }
    if (rc == 3) {
        c->postingState.waitPostContinue = 0;
        return;
    }
    if (old != c->postingState.bytesPosted) {
        ghiCallPostCallback((u8 *)c);
    }
    if (rc == 1) {
        ghiPostCleanupState(c);
        c->postingState.completed = 1;
        c->state = 7;
        ghiCallProgressCallback((u8 *)c, 0, 0);
    }
}

void ghiDoWaiting(GHIConnection *c) {
    s32 rd;
    s32 ex;
    s32 rc;
    gsDebugFormat(8, 3, 0x10, data_0210fe08);
    rc = GSISocketSelect(c->socket, (BOOL *)&rd, 0, (BOOL *)&ex);
    if (rc == -1 || (rc == 1 && ex != 0)) {
        c->completed = 1;
        c->result = 5;
        if (rc == -1) {
            c->socketError = ((s32 (*)(s32))GOAGetLastError)(c->socket);
        } else {
            c->socketError = 0;
        }
        return;
    }
    if (rc == 1 && rd != 0) {
        c->state = 8;
        ghiCallProgressCallback((u8 *)c, 0, 0);
    }
}

static inline s32 IsSpace(s32 ch) {
    s32 bad = 1;
    if (ch >= 0 && ch < 0x80) {
        bad = 0;
    }
    return bad ? 0 : (__ctype_mapC[ch] & 0x100);
}

BOOL ghiParseStatus(GHIConnection *c) {
    s32 major;
    s32 minor;
    s32 code;
    s32 n;
    s32 ch;
    if (STD_TSScanf(c->recvBuffer.data, data_0210fe14, &major, &minor, &code, &n) != 3 || major < 1 || code < 100 || code >= 600) {
        c->completed = 1;
        c->result = 7;
        return FALSE;
    }
    while ((ch = c->recvBuffer.data[n]) != 0 && IsSpace(ch) != 0) {
        n++;
    }
    c->statusMajorVersion = major;
    c->statusMinorVersion = minor;
    c->statusCode = code;
    c->statusStringIndex = n;
    return TRUE;
}

#pragma thumb reset

/* HTTP connection object (same object as w34 W34HConn/W34GConn) */

#pragma thumb on

void ghiDoReceivingStatus(GHIConnection *c) {
    char buf[0x400];
    s32 len;
    s32 rc;
    char *p;
    s32 n;
    gsDebugFormat(8, 3, 0x10, data_0210fe24);
    len = 0x400;
    rc = ghiDoReceive(c, buf, &len);
    if (rc == 3 || rc == 1)
        return;
    if (rc == 0) {
        if (c->encryptor.engine != 0) {
            if (ghiAppendDataToBuffer(&c->decodeBuffer, buf, len) == 0)
                return;
            if (ghiDecryptReceivedData(c) == 0) {
                c->completed = 1;
                c->result = 0x11;
                return;
            }
        } else {
            if (ghiAppendDataToBuffer(&c->recvBuffer, buf, len) == 0)
                return;
        }
    }
    p = strstr(c->recvBuffer.data, data_0210fd98);
    if (p != 0) {
        *p = 0;
        n = p - c->recvBuffer.data;
        if (ghiParseStatus(c) == 0)
            return;
        c->headerStringIndex = n + 2;
        if (c->statusCode == 100 && c->postingState.waitPostContinue != 0) {
            c->postingState.waitPostContinue = 0;
            ghiResetBuffer(&c->recvBuffer);
            c->state = 6;
            ghiCallProgressCallback((u8 *)c, 0, 0);
            gsDebugFormat(8, 0, 0x10, data_0210fe38);
            return;
        }
        c->state = 9;
        ghiCallProgressCallback((u8 *)c, 0, 0);
        return;
    }
    if (rc == 2) {
        c->completed = 1;
        c->result = 7;
        c->socketError = ((s32 (*)(s32))GOAGetLastError)(c->socket);
    }
}

BOOL ghiDeliverIncomingFileData(GHIConnection *c, char *data, s32 len) {
    char *buf;
    s32 n;
    c->fileBytesReceived += len;
    buf = NULL;
    n = 0;
    if (c->fileBytesReceived == c->totalSize || c->connectionClosed != 0) {
        c->completed = 1;
    }
    if (c->type == 0) {
        if (!ghiAppendDataToBuffer(&c->getFileBuffer, data, len)) {
            return FALSE;
        }
        buf = c->getFileBuffer.data;
        n = c->getFileBuffer.len;
    } else if (c->type == 1) {
        if (len != 0) {
            c->completed = 1;
            c->result = 0xd;
            return FALSE;
        }
        buf = data;
        n = len;
    } else if (c->type == 2) {
        buf = data;
        n = len;
    }
    ghiCallProgressCallback((u8 *)c, (s32)buf, n);
    return TRUE;
}

int ghiParseChunkSize(u8 *p) {
    int v;
    if (STD_TSScanf(p + 0x138, data_0210fe4c, &v) != 1)
        return -1;
    return v;
}

void ghiAppendToChunkHeaderBuffer(s32 p0, s32 p1, s32 p2) {
    if ((s32)p2 != 0) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x144);
        if (t0 < 0xa) {
            s32 v1 = (0xa - t0);
            if ((0xa - t0) >= (s32)p2) {
                v1 = (s32)p2;
            }
            memcpy((void *)((s32)((u8 *)p0 + 0x138) + t0), (const void *)p1, v1);
            s32 t2 = (*(u32 *)((u8 *)p0 + 0x144) + v1);
            *(u32 *)((u8 *)p0 + 0x144) = t2;
            *(u8 *)((u8 *)((s32)p0 + t2) + 0x138) = 0;
        }
    }
}

BOOL ghiProcessIncomingFileData(UnkStruct_020a2974 *c, const char *data, s32 len) {
    char *nl;
    s32 n;

    if (c->chunked != 0) {
    while (len > 0) {
        if (c->state == 0) {
            nl = strchr(data, '\n');
            if (nl != NULL) {
                ghiAppendToChunkHeaderBuffer((s32)c, (s32)data, nl - data);
                nl++;
                len -= nl - data;
                data = nl;
                n = c->remain = ghiParseChunkSize((u8 *)c);
                if (n == -1) {
                    c->done = 1;
                    c->err = 7;
                    return FALSE;
                }
                if (n == 0) {
                    c->state = 3;
                    gsDebugFormat(8, 0, 0x20, data_0210fe50);
                } else {
                    c->state = 1;
                    gsDebugFormat(8, 0, 0x20, data_0210fe60, n);
                }
            } else {
                ghiAppendToChunkHeaderBuffer((s32)c, (s32)data, len);
                return TRUE;
            }
        } else if (c->state == 1) {
            n = c->remain;
            if (n >= len) {
                n = len;
            }
            gsDebugFormat(8, 0, 0x20, data_0210fe78, n);
            if (!ghiDeliverIncomingFileData((GHIConnection *)c, (char *)data, n)) {
                return FALSE;
            }
            data += n;
            len -= n;
            c->remain -= n;
            if (c->remain == 0) {
                c->state = 2;
            }
        } else if (c->state == 2) {
            nl = strchr(data, '\n');
            if (nl == NULL) {
                return TRUE;
            }
            nl++;
            len -= nl - data;
            data = nl;
            c->line[0] = 0;
            c->lineLen = 0;
            c->remain = 0;
            c->state = 0;
            gsDebugFormat(8, 0, 0x20, data_0210fe90);
        } else if (c->state == 3) {
            c->done = 1;
            gsDebugFormat(8, 0, 0x20, data_0210fea4);
            return TRUE;
        } else {
            return FALSE;
        }
    }
    return TRUE;
    }
    return ghiDeliverIncomingFileData((GHIConnection *)c, (char *)data, len);
}

#pragma thumb reset

static inline s32 IsSpace_020a2b38(s32 ch)
{
    if (ch < 0 || ch >= 0x80) {
        return 0;
    }
    return __ctype_mapC[ch] & 0x100;
}

#pragma thumb on
#pragma opt_common_subs off

void ghiDoReceivingHeaders(GHIConnection *c)
{
    NumStr_020a2b38 maxStr;
    s32 len;
    s32 hdrOff;
    char *buf;
    char *body;
    s32 rest;
    char *clen;
    char *data;
    char *end;
    char *p;
    char *q;
    s32 r;
    s32 crlf;
    s32 n;
    s32 maxLen;
    s32 cls;
    char *base;

    crlf = 1;
    gsDebugFormat(8, 3, 0x10, data_0210fec0);
    buf = ((void * (*)(u32))gsimalloc)(0x1000);
    if (buf == NULL) {
        c->completed = 1;
        c->result = 1;
        return;
    }
    len = 0x1000;
    r = ghiDoReceive(c, buf, &len);
    if (r == 3 || r == 1) {
        goto done;
    }
    if (r == 0) {
        if (c->encryptor.engine) {
            if (!ghiAppendDataToBuffer(&c->decodeBuffer, buf, len)) {
                goto done;
            }
            if (!ghiDecryptReceivedData(c)) {
                c->completed = 1;
                c->result = 0x11;
                goto done;
            }
        } else if (!ghiAppendDataToBuffer(&c->recvBuffer, buf, len)) {
            goto done;
        }
    }
    data = c->recvBuffer.data;
    hdrOff = c->headerStringIndex;
    if (c->statusCode / 100 == 1 && (strncmp(data + hdrOff, data_0210fd98, 2) == 0 || strncmp(data + hdrOff, data_0210fed4, 2) == 0)) {
        crlf = 0;
        end = data + hdrOff;
    } else {
        end = strstr(data + hdrOff, data_0210fed8);
    }
    if (end == NULL) {
        end = strstr(data + hdrOff, data_0210fed4);
    }
    if (end != NULL) {
        if (crlf == 1) {
            end += 2;
        }
        *end = 0;
        body = end + 2;
        base = c->recvBuffer.data;
        rest = c->recvBuffer.len - (body - base);
        c->recvBuffer.len = end - base + 1;
        c->recvBuffer.pos = end - base + 1;
        cls = c->statusCode / 100;
        if (cls == 1) {
            if (rest != 0) {
                memmove(c->recvBuffer.data, body, rest + 1);
                c->recvBuffer.len = rest;
            } else {
                ghiResetBuffer(&c->recvBuffer);
            }
            if (c->postingState.waitPostContinue) {
                c->postingState.waitPostContinue = 0;
                c->state = 6;
                ghiCallProgressCallback((u8 *)c, (s32)NULL, 0);
            }
            c->state = 8;
            ghiCallProgressCallback((u8 *)c, (s32)NULL, 0);
            goto done;
        }
        if (cls == 3) {
            if (c->redirectCount > 10) {
                c->completed = 1;
                c->result = 0xb;
                goto done;
            }
            p = strstr(data + hdrOff, data_0210fee0);
            if (p != NULL) {
                p += 9;
                while (IsSpace_020a2b38(*p)) {
                    p++;
                }
                q = p;
                while (*q && !IsSpace_020a2b38(*q)) {
                    q++;
                }
                *q = 0;
                if (*p == '/') {
                    n = strlen(c->serverAddress);
                    r = strlen(p);
                    c->redirectURL = ((void * (*)(u32))gsimalloc)(n + 0xe + r);
                    if (c->redirectURL == NULL) {
                        c->completed = 1;
                        c->result = 1;
                    }
                    OS_SPrintf(c->redirectURL, data_0210feec, c->serverAddress, c->serverPort, p);
                    goto done;
                }
                c->redirectURL = (char *)goastrdup((s32)p);
                if (c->redirectURL != NULL) {
                    goto done;
                }
                c->completed = 1;
                c->result = 1;
                goto done;
            }
        }
        clen = strstr(data + hdrOff, data_0210fefc);
        if (clen != NULL) {
            maxStr = data_020fdfc8;
            p = clen + 0x10;
            q = p;
            maxLen = strlen(maxStr.s);
            while (q != NULL && *q != 0 && *q != '\n' && *q != '\r' && *q != ' ') {
                q++;
            }
            n = q - p;
            if (n > maxLen) {
                c->completed = 1;
                c->result = 0x10;
                goto done;
            }
            if (maxLen == n && strncmp(p, maxStr.s, n) >= 0) {
                c->completed = 1;
                c->result = 0x10;
                goto done;
            }
            c->totalSize = ((s32 (*)(const char *))atoi)(p);
        }
        c->chunkedTransfer = strstr(data + hdrOff, data_0210ff0c) ? 1 : 0;
        if (c->chunkedTransfer) {
            c->chunkHeader[0] = 0;
            c->chunkHeaderLen = 0;
            c->chunkBytesLeft = 0;
            c->chunkReadingState = 0;
        }
        if ((u32)(c->type - 3) <= 1) {
            c->completed = 1;
            goto done;
        }
        c->state = 10;
        if (clen != NULL && c->totalSize == 0) {
            c->completed = 1;
            goto done;
        }
        if (rest > 0) {
            ghiProcessIncomingFileData((UnkStruct_020a2974 *)c, body, rest);
        }
    } else if (r == 2) {
        c->completed = 1;
        c->result = 7;
        c->socketError = ((s32 (*)(s32))GOAGetLastError)(c->socket);
    }
done:
    gsifree((s32)buf);
}

#pragma opt_common_subs reset
#pragma thumb reset

/* HTTP connection object (same object as w34 W34HConn/W34GConn) */

#pragma thumb on

void ghiDoReceivingFile(GHIConnection *c) {
    s32 len;
    s32 size;
    u32 start;
    u32 elapsed;
    char *buf;
    s32 rc;
    s32 n;
    start = ((u32 (*)(void))current_time)();
    elapsed = 0;
    gsDebugFormat(8, 3, 0x10, data_0210ff28);
    size = 0x2000;
    buf = ((void * (*)(u32))gsimalloc)(size);
    if (buf == 0) {
        c->completed = 1;
        c->result = 1;
        return;
    }
    while (c->completed == 0 && elapsed < c->maxRecvTime) {
        len = size;
        rc = ghiDoReceive(c, buf, &len);
        if (rc == 3 || rc == 1)
            break;
        if (rc == 2) {
            c->completed = 1;
            if (c->totalSize > 0 && c->fileBytesReceived < c->totalSize)
                c->result = 0xf;
            break;
        }
        if (c->encryptor.engine != 0) {
            if (ghiAppendDataToBuffer(&c->decodeBuffer, buf, len) == 0)
                break;
            c->recvBuffer.len = c->recvBuffer.pos;
            if (ghiDecryptReceivedData(c) == 0) {
                c->completed = 1;
                c->result = 0x11;
                break;
            }
            n = c->recvBuffer.len - c->recvBuffer.pos;
            if (n != 0) {
                if (ghiProcessIncomingFileData((UnkStruct_020a2974 *)c, c->recvBuffer.data + c->recvBuffer.pos, n) == 0)
                    break;
            }
        } else {
            if (ghiProcessIncomingFileData((UnkStruct_020a2974 *)c, buf, len) == 0)
                break;
        }
        elapsed = ((u32 (*)(void))current_time)() - start;
    }
    gsifree((s32)buf);
}

#pragma thumb reset

