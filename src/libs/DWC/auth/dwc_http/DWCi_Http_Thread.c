#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x800];
    u32 f800;
    u8 pad804[0xc];
    void *cb;
    u8 pad814[0x1c];
} UnkSsl_020723d4;

typedef struct {
    u8 pad0[0xc];
    UnkSsl_020723d4 *ssl;
    u8 pad10[0x90];
    UnkSsl_020723d4 sslBody;
} UnkSub_020723d4;

typedef struct {
    char *start;
    char *cur;
    char *end;
    u32 size;
} UnkBuf_020723d4;

typedef struct {
    u8 pad0[0x101c];
    s32 timeout;
    s32 state;
    u8 pad1024[0x100];
    u32 f1124;
    u32 f1128;
    s32 sock;
    s32 useSsl;
    u16 port;
    u16 pad1136;
    UnkSub_020723d4 sub;
    u8 pad1a08[0x2c];
    char *req;
    u8 pad1a38[0xc];
    UnkBuf_020723d4 buf;
    u8 mutex[0x18];
    s32 total;
    s32 recvd;
} UnkCtx_020723d4;

extern char kRootCaList_dwc_http[];
extern s32 CPSMyIp;

void DWCi_Http_InitSocket(UnkCtx_020723d4 *p);
s32 DWCi_Http_ResolveHost(UnkCtx_020723d4 *p);
BOOL DWCi_Http_CheckAbort(UnkCtx_020723d4 *p);
BOOL DWCi_Http_ParseLength(UnkCtx_020723d4 *p);
void DWCi_Http_CertCallback(void);
void CPS_SocUse(void);
void MI_CpuFill8(void *dst, s32 v, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void CPS_SetRootCa(const char *s, s32 n);
void CPS_SetSsl(s32 n);
void CPS_SocBind(s32 a, u16 port, s32 sock);
s32 CPS_TcpConnect(void);
void CPS_SocRelease(void);
void CPS_SocUnRegister(void);
u32 strlen(const char *s);
s32 CPS_SocWrite(const char *s, u32 n);
void CPS_SocFlush(void);
u64 OS_GetTick(void);
s32 CPS_SocGetLength(void);
void *CPS_SocRead(s32 *n);
void OS_LockMutex(void *m);
void OS_UnlockMutex(void *m);
void CPS_SocConsume(s32 n);
void CPS_TcpShutdown(void);
void CPS_TcpClose(void);
u64 _ll_udiv(u64 a, u64 b);


void DWCi_Http_Thread(UnkCtx_020723d4 *p) {
    s32 n;
    UnkSub_020723d4 *sub;
    UnkSsl_020723d4 *ssl;
    UnkBuf_020723d4 *buf;
    s32 sock;
    s32 len;
    s32 max;
    char *cur;
    void *data;
    u64 t0;
    BOOL ready = 0;
    u64 lim;
    s32 timeout;
    char *req;

    sub = &p->sub;
    buf = &p->buf;
    ssl = &p->sub.sslBody;
    timeout = p->timeout;
    if (timeout <= 0) {
        timeout = 60000;
    }
    DWCi_Http_InitSocket(p);
    sock = DWCi_Http_ResolveHost(p);
    if (sock == 0) {
        p->state = 2;
        return;
    }
    p->sock = sock;
    CPS_SocUse();
    if (p->useSsl == 1) {
        MI_CpuFill8(ssl, 0, sizeof(UnkSsl_020723d4));
        ssl->cb = DWCi_Http_CertCallback;
        ssl->f800 = p->f1124;
        sub->ssl = ssl;
        CPS_SetRootCa(kRootCaList_dwc_http, 0xc);
        CPS_SetSsl(1);
    }
    CPS_SocBind(0, p->port, sock);
    if (CPS_TcpConnect()) {
        p->state = 3;
        CPS_SocRelease();
        CPS_SocUnRegister();
        return;
    }
    req = p->req;
    n = CPS_SocWrite(req, strlen(req));
    if (n <= 0) {
        p->state = 5;
        goto fail;
    }
    CPS_SocFlush();
    if (!DWCi_Http_CheckAbort(p)) {
        p->state = 7;
        goto fail;
    }
    buf->cur = buf->start;
    buf->end = buf->start + buf->size;
    t0 = OS_GetTick();
    lim = timeout;
    for (;;) {
        if (CPSMyIp == 0) {
            p->state = 5;
            goto fail;
        }
        n = CPS_SocGetLength();
        if (n < 0) {
            break;
        }
        if (n > 0) {
            t0 = OS_GetTick();
            data = CPS_SocRead(&n);
            if (data == 0) {
                break;
            }
            len = n;
            max = buf->end - 1 - buf->cur;
            if (len >= max) {
                len = max;
            }
            MI_CpuCopy8(data, buf->cur, len);
            cur = buf->cur;
            buf->cur = cur + len;
            cur[len] = 0;
            if (ready == 1) {
                OS_LockMutex(p->mutex);
                p->recvd += len;
                OS_UnlockMutex(p->mutex);
            } else {
                ready = DWCi_Http_ParseLength(p);
            }
            if ((u32)n > (u32)len) {
                CPS_SocConsume(n);
                break;
            }
            CPS_SocConsume(len);
        }
        if (p->total >= 0 && p->recvd >= p->total) {
            break;
        }
        if (lim < _ll_udiv((OS_GetTick() - t0) << 6, 0x82ea)) {
            p->state = 6;
            goto fail;
        }
        if (!DWCi_Http_CheckAbort(p)) {
            p->state = 7;
            goto fail;
        }
    }
    CPS_TcpShutdown();
    CPS_TcpClose();
    CPS_SocRelease();
    CPS_SocUnRegister();
    p->state = 8;
    return;
fail:
    CPS_TcpShutdown();
    CPS_TcpClose();
    CPS_SocRelease();
    CPS_SocUnRegister();
}

#pragma thumb reset
