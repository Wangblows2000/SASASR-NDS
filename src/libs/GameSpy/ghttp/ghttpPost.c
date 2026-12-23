#include <nitro/types.h>
#include "libs/GameSpy/ghttp/ghttpPost.h"
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/common/gsXML.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/ghttp/ghttpBuffer.h"
#include "libs/GameSpy/ghttp/ghttpCommon.h"
#include "libs/GameSpy/ghttp/ghttpProcess.h"
#include "libs/MSL/common/direct_io.h"
#include "libs/MSL/common/file_io.h"
#include "libs/MSL/common/file_pos.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/os/os_printf.h"

typedef struct UnkEnt_020a12b4 UnkEnt_020a12b4;
typedef struct UnkParts_020a1d24 UnkParts_020a1d24;

struct UnkParts_020a1d24 {
    DArrayImplementation *list;       /* 0x00 */
    s32 idx;            /* 0x04 */
};

struct UnkEnt_020a12b4 {
    void *item;
    s32 unk4;
    s32 unk8;
    s32 unkC;
};

#pragma thumb on

s32 ghiIsPostAutoFree(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x18);
}

void ghiFreePost(u8 *p0) {
    ArrayFree((DArrayImplementation *)(*(u32 *)p0));
    gsifree((s32)p0);
}

s32 ghiPostGetContentType(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x160);
    if (t0 == 0) {
        return (s32)data_0210fa08;
    }
    if (*(u32 *)((u8 *)t0 + 0x14) != 0) {
        return (s32)data_0210fa0c;
    }
    if (*(u32 *)((u8 *)t0 + 0xc) != 0) {
        return (s32)data_0210fa20;
    }
    if (*(u32 *)((u8 *)t0 + 0x10) != 0) {
        return (s32)data_0210fa64;
    }
    return (s32)data_0210fa70;
}

s32 ghiPostGetNoFilesContentLength(UnkReq_020a0f78 *r) {
    UnkPost_020a0f78 *post = r->post;
    s32 total = 0;
    s32 n;
    s32 i;
    GHIPostData *e;
    n = ArrayLength((u8 *)post->parts);
    if (n == 0) {
        return total;
    }
    for (i = 0; i < n; i++) {
        e = (GHIPostData *)ArrayNth(post->parts, i);
        if (e->type == 0) {
            total += strlen(e->name); total += e->data.string.len; total += e->data.string.extendedChars * 2; total += 1;
        } else if (e->type == 3) {
            total += gsXmlWriterGetDataLength((void *)e->data.string.string);
        }
    }
    return total + (n - 1);
}

s32 ghiPostGetHasFilesContentLength(UnkConn_020a0fd8 *c) {
    s32 count;
    UnkPost_020a0fd8 *post;
    GHIPostData *e;
    s32 total;
    s32 i;
    s32 pad;
    s32 n;

    post = c->post;
    total = 0;
    if (sPostPartLengths.boundaryLen == 0) {
        if (post->raw != 0) {
            sPostPartLengths.boundaryLen = 12;
            sPostPartLengths.stringLen = 12;
            sPostPartLengths.fileLen = 12;
            sPostPartLengths.xmlLen = 12;
            sPostPartLengths.endLen = total;
        } else {
            n = ((s32 (*)(const char *))strlen)(data_0210fa94);
            sPostPartLengths.boundaryLen = n;
            sPostPartLengths.stringLen = n + 0x2f;
            sPostPartLengths.fileLen = n + 0x4c;
            sPostPartLengths.xmlLen = total;
            sPostPartLengths.endLen = n + 4;
        }
    }
    count = ArrayLength(post->list);
    for (i = 0; i < count; i++) {
        e = (GHIPostData *)ArrayNth(post->list, i);
        if (e->type == 0) {
            total += sPostPartLengths.stringLen;
            total += ((s32 (*)(const char *))strlen)(e->name);
            total += e->data.string.len;
        } else if (e->type == 1) {
            s32 raw;
            s32 vlen;
            total += sPostPartLengths.fileLen;
            total += ((s32 (*)(const char *))strlen)(e->name);
            total += ((s32 (*)(const char *))strlen)(e->data.fileDisk.reportFilename);
            vlen = ((GHIPostData *)ArrayNth(c->lens, i))->data.string.len;
            total += vlen;
            raw = post->raw;
            if (raw == 0) {
                total += ((s32 (*)(const char *))strlen)((char *)e->data.string.len);
            }
            if (raw != 0) {
                pad = 4 - ((s32 (*)(const char *))strlen)(e->name) % 4;
                if (pad != 4) total += pad;
                pad = 4 - ((s32 (*)(const char *))strlen)(e->data.fileDisk.reportFilename) % 4;
                if (pad != 4) total += pad;
                pad = 4 - vlen % 4;
                if (pad != 4) total += pad;
            }
        } else if (e->type == 2) {
            s32 raw;
            char *name;
            char *file;
            s32 len;
            total += sPostPartLengths.fileLen;
            name = e->name;
            total += ((s32 (*)(const char *))strlen)(name);
            file = (char *)e->data.fileMemory.reportFilename;
            total += ((s32 (*)(const char *))strlen)(file);
            len = e->data.string.len;
            total += len;
            raw = post->raw;
            if (raw == 0) {
                total += ((s32 (*)(const char *))strlen)(e->data.fileDisk.reportFilename);
            }
            if (raw != 0) {
                pad = 4 - ((s32 (*)(const char *))strlen)(name) % 4;
                if (pad != 4) total += pad;
                pad = 4 - ((s32 (*)(const char *))strlen)(file) % 4;
                if (pad != 4) total += pad;
                pad = 4 - len % 4;
                if (pad != 4) total += pad;
            }
        } else if (e->type == 3) {
            total += sPostPartLengths.xmlLen;
            total += gsXmlWriterGetDataLength((void *)e->data.string.string);
            pad = 4 - gsXmlWriterGetDataLength((void *)e->data.string.string) % 4;
            if (pad != 4) total += pad;
            total += ((s32 (*)(const char *))strlen)(data_0210fabc);
            pad = 4 - ((s32 (*)(const char *))strlen)(data_0210fabc) % 4;
            if (pad != 4) total += pad;
            total += ((s32 (*)(const char *))strlen)(data_0210fac4);
            pad = 4 - ((s32 (*)(const char *))strlen)(data_0210fac4) % 4;
            if (pad != 4) total += pad;
        } else {
            return 0;
        }
    }
    return total + sPostPartLengths.endLen;
}

s32 ghiPostGetContentLength(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x160);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = *(u32 *)((u8 *)t0 + 0xc);
    if (t1 != 0) {
        s32 t2 = ((s32 (*)())ghiPostGetHasFilesContentLength)(p0, t1);
        return t2;
    }
    s32 t3 = ((s32 (*)())ghiPostGetNoFilesContentLength)();
    return t3;
}

BOOL ghiPostStateInit(UnkPart_020a1238 *p) {
    s32 type = p->desc->type;
    p->size = -1;
    if (type != 0) {
        if (type == 1) {
            if (p->file == 0) {
                return FALSE;
            }
            if (fseek(p->file, 0, 2) != 0) {
                return FALSE;
            }
            p->len = ftell(p->file);
            if (p->len == -1) {
                return FALSE;
            }
            rewind(p->file);
        } else if (type != 2 && type != 3) {
            return FALSE;
        }
    }
    return TRUE;
}

void ghiPostStateCleanup(u8 *p0) {
    s32 t0 = *(u32 *)*(u32 *)p0;
    if (t0 != 0) {
        if (t0 == 1) {
            s32 t1 = *(u32 *)((u8 *)p0 + 0x8);
            if (t1 != 0) {
                fclose((W192File_fclose *)t1);
            }
            *(u32 *)((u8 *)p0 + 0x8) = 0;
        }
    }
}

BOOL ghiPostInitState(UnkStruct_020a12b4 *c) {
    GHIPostPartLengths *form = c->form;
    s32 i;
    s32 n;
    if (form == NULL) {
        return FALSE;
    }
    i = 0;
    c->unk168 = 0;
    c->unk16C = 0;
    c->unk170 = 0;
    c->unk180 = 0;
    c->unk174 = form->endLen;
    c->unk178 = form->fileLen;
    n = ArrayLength((u8 *)form->xmlLen);
    c->ents = ArrayNew(0x10, n, NULL);
    if (c->ents == NULL) {
        return i;
    }
    for (; i < n; i++) {
        void *item = ArrayNth((DArrayImplementation *)c->form->xmlLen, i);
        UnkEnt_020a12b4 e = {0};
        e.item = item;
        if (!ghiPostStateInit((UnkPart_020a1238 *)&e)) {
            for (i--; i >= 0; i--) {
                ghiPostStateCleanup(ArrayNth(c->ents, i));
            }
            ArrayFree(c->ents);
            c->ents = NULL;
            return FALSE;
        }
        ArrayAppend((u8 *)c->ents, (s32)&e);
    }
    c->unk170 = ghiPostGetContentLength((s32)c);
    if (c->form->boundaryLen == 1) {
        c->unk17C = TRUE;
    } else {
        c->unk17C = FALSE;
    }
    return TRUE;
}

void ghiPostCleanupState(GHIConnection *r) {
    s32 n;
    s32 i;
    if (r->postingState.states != 0) {
        n = ArrayLength((u8 *)r->postingState.states);
        for (i = 0; i < n; i++) {
            ghiPostStateCleanup(ArrayNth(r->postingState.states, i));
        }
        ArrayFree(r->postingState.states);
        r->postingState.states = 0;
    }
    if (r->post != 0 && r->post->autoFree != 0) {
        ghiFreePost((u8 *)r->post);
        r->post = 0;
    }
}

BOOL ghiPostStringStateDoPosting(GHIPostPartLengths **pitem, GHIConnection *c) {
    GHIPostPartLengths *it = *pitem;
    const char *s;
    UnkHex_020a140c hex;
    GHIBuffer *buf;
    s32 i;
    s32 ch;
    if (it->stringLen == 0) {
        return TRUE;
    }
    if (c->post->hasFiles == 0 && c->post->hasSoap == 0 && it->boundaryLen != 0) {
        s = (const char *)it->fileLen;
        hex = data_020fdfc4;
        if (c->encryptor.engine == 0) {
            buf = &c->sendBuffer;
        } else {
            buf = &c->encodeBuffer;
        }
        for (i = 0; (ch = s[i]) != 0; i++) {
            if (strchr(data_0210f9c4, ch)) {
                ((BOOL (*)(GHIBuffer *, s32))ghiAppendCharToBuffer)(buf, ch);
            } else if (ch == ' ') {
                ((BOOL (*)(GHIBuffer *, s32))ghiAppendCharToBuffer)(buf, '+');
            } else {
                hex.c[1] = data_0210faf0[ch / 16];
                hex.c[2] = data_0210faf0[ch % 16];
                ghiAppendDataToBuffer(buf, hex.c, 3);
            }
        }
    } else {
        switch (ghiTrySendThenBuffer(c, (const char *)it->fileLen, it->stringLen)) {
        case 0:
            return FALSE;
        default:
            return TRUE;
        }
    }
    if (c->encryptor.engine == 0) {
        if (!ghiSendBufferedData(c)) {
            return FALSE;
        }
        if (c->sendBuffer.pos == c->sendBuffer.len) {
            ghiResetBuffer(&c->sendBuffer);
        }
        return TRUE;
    }
    return TRUE;
}

static inline BOOL W1(GHIConnection *c, void *data, char *pad, s32 padLen) {
    if (!ghiTrySendThenBuffer(c, (const char *)gsXmlWriterGetData(data), gsXmlWriterGetDataLength(data))) {
        return FALSE;
    }
    if (!ghiTrySendThenBuffer(c, pad, padLen)) {
        return FALSE;
    }
    return TRUE;
}
BOOL ghiPostXmlStateDoPosting(UnkItem_020a1524 **pitem, GHIConnection *c) {
    void *data = (*pitem)->data;
    char pad[3] = {0, 0, 0};
    s32 padLen = 0;
    if (c->post->useDIME != 0) {
        padLen = 4 - gsXmlWriterGetDataLength(data) % 4;
        if (padLen == 4) {
            padLen = 0;
        }
    }
    if (c->encryptor.engine == 0) {
        return W1(c, data, pad, padLen);
    }
    if (!ghiAppendDataToBuffer(&c->encodeBuffer, (const char *)gsXmlWriterGetData(data), gsXmlWriterGetDataLength(data)) ||
        !ghiAppendDataToBuffer(&c->encodeBuffer, pad, padLen) ||
        !ghiEncryptDataToBuffer((UnkObj_0209ec58 *)&c->sendBuffer, c->encodeBuffer.data, c->encodeBuffer.len)) {
        return FALSE;
    }
    ghiResetBuffer(&c->encodeBuffer);
    if (!ghiSendBufferedData(c)) {
        return FALSE;
    }
    if (c->sendBuffer.pos == c->sendBuffer.len) {
        ghiResetBuffer(&c->sendBuffer);
    }
    return TRUE;
}

s32 ghiPostFileDiskStateDoPosting(UnkStream_020a1610 *st, GHIConnection *c) {
    char buf[0x1000];
    s32 n;
    BOOL ok;
    do {
        n = fread(buf, 1, 0x1000, st->file);
        if (n <= 0) {
            c->completed = 1;
            c->result = 14;
            return 0;
        }
        st->pos += n;
        if (st->pos > st->size) {
            c->completed = 1;
            c->result = 14;
            return 0;
        }
        ok = ghiTrySendThenBuffer(c, buf, n);
        if (!ok) {
            return 0;
        }
        if (st->pos == st->size) {
            if (c->post->useDIME != 0) {
                char pad[3] = {0, 0, 0};
                s32 padLen = 4 - st->size % 4;
                if (padLen != 4 && padLen > 0 && !ghiTrySendThenBuffer(c, pad, padLen)) {
                    return 0;
                }
            }
            return 1;
        }
    } while (ok == 1);
    return 2;
}

s32 ghiPostFileMemoryStateDoPosting(UnkMem_020a1738 *m, GHIConnection *c) {
    UnkItem_020a1738 *it = m->it;
    s32 len = it->len;
    s32 pos;
    s32 r;
    s32 n;
    BOOL ok;
    if (len == 0) {
        return 1;
    }
    if (c->encryptor.engine == 0) {
        do {
            pos = m->pos;
            r = ghiDoSend(c, it->data + pos, len - pos);
            if (r == -1) {
                return 0;
            }
            m->pos += r;
            it = m->it;
            len = it->len;
            if (len == m->pos) {
                if (c->post->useDIME != 0) {
                    char pad[3] = {0, 0, 0};
                    s32 padLen = 4 - it->len % 4;
                    if (padLen != 4 && padLen > 0 && !ghiTrySendThenBuffer(c, pad, padLen)) {
                        return 0;
                    }
                }
                return 1;
            }
        } while (r != 0);
        return 2;
    }
    do {
        pos = m->pos;
        n = len - pos;
        if (n >= 0x3f01) {
            n = 0x3f01;
        }
        ok = ghiTrySendThenBuffer(c, it->data + pos, n);
        if (!ok) {
            return 0;
        }
        m->pos += n;
        it = m->it;
        len = it->len;
        if (len == m->pos) {
            if (c->post->useDIME != 0) {
                char pad[3] = {0, 0, 0};
                s32 padLen = 4 - it->len % 4;
                if (padLen != 4 && padLen > 0 && !ghiTrySendThenBuffer(c, pad, padLen)) {
                    return 0;
                }
            }
            return 1;
        }
    } while (ok == 1);
    return 2;
}

#define HTONS(x) ((u16)((((u16)(x) >> 8) & 0xff) | (((u16)(x) << 8) & 0xff00)))
#define HTONL(x) ((((x) << 24) & 0xff000000) | ((((x) << 8) & 0xff0000) | ((((x) >> 24) & 0xff) | (((x) >> 8) & 0xff00))))

s32 ghiPostStateDoPosting(UnkMem_020a1858 *m, UnkConn_020a1858 *c, s32 a2, s32 a3) {
    char buf[0x800];
    GHIDimeHeader hb;
    GHIDimeHeader ha;

    s32 off = 0;
    s32 pad;
    if (m->pos == -1) {
        GHIPostData *p;
        m->pos = off;
        p = c->post;
        if (p->data.string.len == 0 && p->data.string.invalidChars == 0) {
            if (a2) OS_SPrintf(buf, data_0210fb04, m->ent->name);
            else OS_SPrintf(buf, data_0210fb08, m->ent->name);
        } else {
            UnkEnt_020a1858 *e = m->ent;
            if (e->type == 0) {
                OS_SPrintf(buf, data_0210fb64, a2 ? data_0210fb10 : data_0210fb38, e->name);
            } else if (e->type == 3) {
                if (p->data.string.extendedChars != 0) {
                    off = 0;
                    hb.versionAndFlags = 8;
                    if (a2) hb.versionAndFlags |= 4;
                    if (a3) hb.versionAndFlags |= 2;
                    hb.typeFormat = 0x20;
                    hb.optionsLength = 0;
                    hb.idLength = HTONS((s16)strlen(data_0210fabc));
                    hb.typeLength = HTONS((s16)strlen(data_0210fac4));
                    hb.dataLength = HTONL(((u32 (*)(void *))gsXmlWriterGetDataLength)(m->ent->buf));
                    __memcpy(buf, &hb, 12);
                    off += 12;
                    __memcpy(buf + off, data_0210fabc, 8);
                    off += strlen(data_0210fabc);
                    pad = 4 - strlen(data_0210fabc) % 4;
                    if (pad != 4) {
                        while (pad-- > 0) buf[off++] = 0;
                    }
                    __memcpy(buf + off, data_0210fac4, 0x2a);
                    off += strlen(data_0210fac4);
                    pad = 4 - strlen(data_0210fac4) % 4;
                    if (pad != 4) {
                        while (pad-- > 0) buf[off++] = 0;
                    }
                } else {
                    buf[0] = 0;
                }
            } else if (e->type == 1 || e->type == 2) {
                char *s2;
                u32 v;
                char *s3;
                if (e->type == 1) {
                    v = m->unkc;
                    s3 = (char *)e->len;
                    s2 = e->val;
                } else {
                    v = e->len;
                    s3 = e->val;
                    s2 = e->file;
                }
                if (p->data.string.extendedChars != 0) {
                    const char *name;
                    const char *name2;
                    off = 0;
                    ha.versionAndFlags = 8;
                    if (a2) ha.versionAndFlags |= 4;
                    if (a3) ha.versionAndFlags |= 2;
                    ha.typeFormat = 0x10;
                    ha.optionsLength = 0;
                    name = m->ent->name;
                    ha.idLength = HTONS((s16)strlen(name));
                    ha.typeLength = HTONS((s16)strlen(s2));
                    ha.dataLength = HTONL(v);
                    __memcpy(buf, &ha, 12);
                    off += 12;
                    strcpy(buf + off, m->ent->name);
                    name2 = m->ent->name;
                    off += strlen(name2);
                    pad = 4 - strlen(name2) % 4;
                    if (pad != 4) {
                        while (pad-- > 0) buf[off++] = 0;
                    }
                    strcpy(buf + off, s2);
                    off += strlen(s2);
                    pad = 4 - strlen(s2) % 4;
                    if (pad != 4) {
                        while (pad-- > 0) buf[off++] = 0;
                    }
                } else {
                    OS_SPrintf(buf, data_0210fb94, a2 ? data_0210fb10 : data_0210fb38, e->name, s3, s2);
                }
            }
        }
        /* The final reset call is written in both branches; the compiler tail-merges it. */
        if (c->unk194 == 0) {
            s32 r;
            if (off == 0) off = strlen(buf);
            r = ghiTrySendThenBuffer((GHIConnection *)c, buf, off);
            if (r == 0) return 0;
            if (r == 2) return 2;
            ghiResetBuffer((GHIBuffer *)c->send);
        } else {
            if (off == 0) off = strlen(buf);
            if (!ghiEncryptDataToBuffer((UnkObj_0209ec58 *)c->send, buf, off)) return 0;
            if (!ghiSendBufferedData((GHIConnection *)c)) return 0;
            if (c->unk64 < c->unk60) return 2;
            ghiResetBuffer((GHIBuffer *)c->send);
        }
    }
    if (m->ent->type == 0) return ghiPostStringStateDoPosting((GHIPostPartLengths **)m, (GHIConnection *)c);
    if (m->ent->type == 3) return ghiPostXmlStateDoPosting((UnkItem_020a1524 **)m, (GHIConnection *)c);
    if (m->ent->type == 1) return ghiPostFileDiskStateDoPosting((UnkStream_020a1610 *)m, (GHIConnection *)c);
    return ghiPostFileMemoryStateDoPosting((UnkMem_020a1738 *)m, (GHIConnection *)c);
}

s32 ghiPostDoPosting(GHIConnection *c) {
    UnkParts_020a1d24 *parts = &(*(UnkParts_020a1d24 *)&c->postingState);
    s32 count = ArrayLength((u8 *)parts->list);
    s32 r;
    const char *s;
    void *item;
    s32 i;
    BOOL first;
    BOOL last;
    if (c->sendBuffer.pos < c->sendBuffer.len) {
        if (!ghiSendBufferedData(c)) {
            return 0;
        }
        if (c->sendBuffer.pos < c->sendBuffer.len) {
            return 2;
        }
        ghiResetBuffer(&c->sendBuffer);
        if (c->postingState.waitPostContinue != 0) {
            return 3;
        }
        if ((*(UnkParts_020a1d24 *)&c->postingState).idx == count) {
            return 1;
        }
    }
    if (c->postingState.waitPostContinue != 0) {
        if (c->post->hasFiles != 0 || c->post->hasSoap != 0) {
            s = data_0210fbe8;
            r = ghiTrySendThenBuffer(c, s, strlen(s));
            if (r == 0) {
                return 0;
            }
            if (r == 2) {
                return 2;
            }
            if (c->postingState.waitPostContinue == 1) {
                return 3;
            }
        } else {
            c->postingState.waitPostContinue = 0;
        }
    }
    for (; parts->idx < count; parts->idx++) {
        item = ArrayNth(parts->list, parts->idx);
        i = parts->idx;
        last = i == ArrayLength((u8 *)parts->list) - 1;
        first = i == 0;
        r = ghiPostStateDoPosting(item, (UnkConn_020a1858 *)c, first, last);
        if (r == 0) {
            return 0;
        }
        if (r == 2) {
            return 2;
        }
    }
    if (c->encryptor.engine != 0 && c->encodeBuffer.len > 0) {
        if (!ghiEncryptDataToBuffer((UnkObj_0209ec58 *)&c->sendBuffer, c->encodeBuffer.data, c->encodeBuffer.len)) {
            return 0;
        }
        ghiResetBuffer(&c->encodeBuffer);
    }
    if (c->post->hasFiles != 0 && c->post->useDIME == 0) {
        s = data_0210fbec;
        if (!ghiTrySendThenBuffer(c, s, strlen(s))) {
            return 0;
        }
    }
    if (c->sendBuffer.pos < c->sendBuffer.len) {
        return 2;
    }
    return 1;
}

#pragma thumb reset

