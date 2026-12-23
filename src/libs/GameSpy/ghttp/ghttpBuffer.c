#include <nitro/types.h>
#include "libs/GameSpy/ghttp/ghttpBuffer.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/ghttp/ghttpCommon.h"
#include "libs/GameSpy/ghttp/ghttpProcess.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/os/os_printf.h"

#pragma thumb on

s32 ghiResizeBuffer(u8 *p0, s32 p1) {
    if ((s32)p0 == 0) {
        return 0;
    }
    if ((s32)p1 <= 0) {
        return 0;
    }
    s32 t0 = (*(u32 *)((u8 *)p0 + 0x8) + (s32)p1);
    s32 t1 = ((s32 (*)())gsirealloc)(*(u32 *)((u8 *)p0 + 0x4), (*(u32 *)((u8 *)p0 + 0x8) + (s32)p1));
    if (t1 == 0) {
        return 0;
    }
    *(u32 *)((u8 *)p0 + 0x4) = t1;
    *(u32 *)((u8 *)p0 + 0x8) = t0;
    return 1;
}

s32 ghiInitBuffer(s32 p0, u8 *p1, s32 p2, s32 p3) {
    if ((s32)p0 == 0) {
        return 0;
    }
    if ((s32)p1 == 0) {
        return 0;
    }
    if ((s32)p2 <= 0) {
        return 0;
    }
    if ((s32)p3 <= 0) {
        return 0;
    }
    *(u32 *)p1 = p0;
    *(u32 *)((u8 *)p1 + 0x4) = 0;
    *(u32 *)((u8 *)p1 + 0x8) = 0;
    *(u32 *)((u8 *)p1 + 0xc) = 0;
    *(u32 *)((u8 *)p1 + 0x10) = 0;
    *(u32 *)((u8 *)p1 + 0x14) = p3;
    *(u32 *)((u8 *)p1 + 0x18) = 0;
    *(u32 *)((u8 *)p1 + 0x1c) = 0;
    *(u32 *)((u8 *)p1 + 0x20) = 0;
    s32 t0 = ghiResizeBuffer(p1, p2);
    if (t0 == 0) {
        return 0;
    }
    *(u8 *)*(u32 *)((u8 *)p1 + 0x4) = 0;
    return 1;
}

s32 ghiInitFixedBuffer(s32 p0, u8 *p1, u8 *p2, s32 p3) {
    if ((s32)p0 == 0) {
        return 0;
    }
    if ((s32)p1 == 0) {
        return 0;
    }
    if ((s32)p2 == 0) {
        return 0;
    }
    if ((s32)p3 <= 0) {
        return 0;
    }
    *(u32 *)p1 = p0;
    *(u32 *)((u8 *)p1 + 0x8) = p3;
    *(u32 *)((u8 *)p1 + 0x4) = (u32)p2;
    *(u32 *)((u8 *)p1 + 0xc) = 0;
    *(u32 *)((u8 *)p1 + 0x10) = 0;
    *(u32 *)((u8 *)p1 + 0x14) = 0;
    *(u32 *)((u8 *)p1 + 0x18) = 1;
    *(u32 *)((u8 *)p1 + 0x1c) = 1;
    *(u32 *)((u8 *)p1 + 0x20) = 0;
    *(u8 *)p2 = 0;
    return 1;
}

s32 ghiInitReadOnlyBuffer(s32 p0, u8 *p1, s32 p2, s32 p3) {
    if ((s32)p0 == 0) {
        return 0;
    }
    if ((s32)p1 == 0) {
        return 0;
    }
    if ((s32)p2 == 0) {
        return 0;
    }
    if ((s32)p3 <= 0) {
        return 0;
    }
    *(u32 *)p1 = p0;
    *(u32 *)((u8 *)p1 + 0x10) = 0;
    *(u32 *)((u8 *)p1 + 0x14) = 0;
    *(u32 *)((u8 *)p1 + 0x4) = p2;
    *(u32 *)((u8 *)p1 + 0x8) = p3;
    *(u32 *)((u8 *)p1 + 0x18) = 1;
    *(u32 *)((u8 *)p1 + 0x1c) = 1;
    *(u32 *)((u8 *)p1 + 0x20) = 1;
    *(u32 *)((u8 *)p1 + 0xc) = p3;
    return 1;
}

void ghiFreeBuffer(u8 *p0) {
    if ((s32)p0 != 0) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
        if (t0 != 0) {
            s32 t1 = *(u32 *)((u8 *)p0 + 0x1c);
            if (t1 == 0) {
                ((s32 (*)())gsifree)(t0, t1);
            }
            ((s32 (*)())memset)(p0, 0, 0x24);
        }
    }
}

BOOL ghiAppendDataToBuffer(GHIBuffer *b, const char *s, s32 n) {
    s32 newLen;
    if (b == 0) {
        return FALSE;
    }
    if (s == 0) {
        return FALSE;
    }
    if (n < 0) {
        return FALSE;
    }
    if (b->readOnly != 0) {
        return FALSE;
    }
    if (n == 0) {
        n = strlen(s);
    }
    newLen = b->len + n;
    while (newLen >= b->size) {
        if (b->fixed != 0) {
            b->connection->completed = 1;
            b->connection->result = 2;
            return FALSE;
        }
        if (!ghiResizeBuffer((u8 *)b, b->sizeIncrement)) {
            b->connection->completed = 1;
            b->connection->result = 1;
            return FALSE;
        }
    }
    memcpy(b->data + b->len, s, n);
    b->len = newLen;
    b->data[newLen] = 0;
    return TRUE;
}

BOOL ghiEncryptDataToBuffer(UnkObj_0209ec58 *o, const char *s, s32 len) {
    s32 done = 0;
    s32 avail = 0;
    s32 chunk;
    s32 r;
    if (o == NULL) {
        return done;
    }
    if (s == NULL) {
        return done;
    }
    if (len < 0) {
        return done;
    }
    if (o->unk20 != 0) {
        return done;
    }
    if (o->ctx->unk194 == NULL || o->ctx->unk19C == NULL) {
        return ghiAppendDataToBuffer((GHIBuffer *)o, s, len);
    }
    if (len == 0) {
        len = strlen(s);
    }
    if (len == 0) {
        return TRUE;
    }
    avail = o->size - o->used;
    do {
        chunk = len < 0x3f01 ? len : 0x3f01;
        r = o->ctx->cb1A8(o->ctx, o->ctx->sub, s + done, len, o->buf + o->used, &avail);
        if (r == 2) {
            if (!ghiResizeBuffer((u8 *)o, o->unk14)) {
                return FALSE;
            }
            avail = o->size - o->used;
        } else if (r == 1) {
            done += chunk;
            o->used = o->size - avail;
        } else {
            gsDebugFormat(8, 4, 2, data_0210f66c, r);
            return FALSE;
        }
    } while (done < len);
    return TRUE;
}

BOOL ghiAppendHeaderToBuffer(GHIBuffer *b, const char *key, const char *value) {
    BOOL ret = FALSE;
    if (!ghiAppendDataToBuffer(b, key, 0)) {
        return ret;
    }
    if (!ghiAppendDataToBuffer(b, data_0210f6ac, 2)) {
        return ret;
    }
    if (!ghiAppendDataToBuffer(b, value, 0)) {
        return ret;
    }
    if (ghiAppendDataToBuffer(b, data_0210f6b0, 2)) {
        ret = TRUE;
    }
    return ret;
}

BOOL ghiAppendCharToBuffer(GHIBuffer *b, char c) {
    if (b == 0) {
        return FALSE;
    }
    if (b->readOnly != 0) {
        return FALSE;
    }
    if (b->len + 1 >= b->size) {
        if (b->fixed != 0) {
            b->connection->completed = 1;
            b->connection->result = 2;
            return FALSE;
        }
        if (!ghiResizeBuffer((u8 *)b, b->sizeIncrement)) {
            b->connection->completed = 1;
            b->connection->result = 1;
            return FALSE;
        }
    }
    b->data[b->len] = c;
    b->len++;
    b->data[b->len] = 0;
    return TRUE;
}

BOOL ghiAppendIntToBuffer(GHIBuffer *b, s32 v) {
    char tmp[16];
    OS_SPrintf(tmp, data_0210f6b4, v);
    return ghiAppendDataToBuffer(b, tmp, 0);
}

void ghiResetBuffer(GHIBuffer *b) {
    b->len = 0;
    b->pos = 0;
    if (b->readOnly == 0) {
        b->data[0] = 0;
    }
}

BOOL ghiSendBufferedData(GHIConnection *c) {
    s32 wr;
    s32 ex;
    s32 rc;
    s32 n;
    do {
        rc = GSISocketSelect(c->socket, 0, (BOOL *)&wr, (BOOL *)&ex);
        if (rc == -1 || (rc == 1 && ex != 0)) {
            c->completed = 1;
            c->result = 5;
            c->socketError = (rc == -1) ? ((s32 (*)(s32))GOAGetLastError)(c->socket) : 0;
            return FALSE;
        }
        if (rc < 1 || wr == 0) {
            return TRUE;
        }
        n = ghiDoSend(c, c->sendBuffer.data + c->sendBuffer.pos, c->sendBuffer.len - c->sendBuffer.pos);
        if (n == -1) {
            return FALSE;
        }
        c->sendBuffer.pos += n;
    } while (c->sendBuffer.pos < c->sendBuffer.len);
    return TRUE;
}

BOOL ghiReadDataFromBufferFixed(GHIBuffer *b, void *dst, s32 n) {
    if (n == 0) {
        return TRUE;
    }
    if (b->len < n) {
        return FALSE;
    }
    memcpy(dst, b->data + b->pos, n);
    b->pos += n;
    return TRUE;
}

#pragma thumb reset

