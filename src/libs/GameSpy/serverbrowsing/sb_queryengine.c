#include <nitro/types.h>
#include "libs/GameSpy/serverbrowsing/sb_queryengine.h"
#include "libs/DWC/aoss/aoss.h"
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/GameSpy/common/gsAvailable.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/qr2/qr2regkeys.h"
#include "libs/GameSpy/serverbrowsing/sb_server.h"
#include "libs/GameSpy/serverbrowsing/sb_serverbrowsing.h"
#include "libs/GameSpy/serverbrowsing/sb_serverlist.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/strtoul.h"

#pragma thumb on

void FIFOAddRear(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    if (t0 != 0) {
        *(u32 *)((u8 *)t0 + 0x24) = (u32)p1;
    }
    *(u32 *)((u8 *)p0 + 0x4) = (u32)p1;
    *(u32 *)((u8 *)p1 + 0x24) = 0;
    if (*(u32 *)p0 == 0) {
        *(u32 *)p0 = (u32)p1;
    }
    *(u32 *)((u8 *)p0 + 0x8) = (*(u32 *)((u8 *)p0 + 0x8) + 0x1);
}

void FIFOAddFront(u8 *p0, u8 *p1) {
    *(u32 *)((u8 *)p1 + 0x24) = *(u32 *)p0;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    *(u32 *)p0 = (u32)p1;
    if (t0 == 0) {
        *(u32 *)((u8 *)p0 + 0x4) = (u32)p1;
    }
    *(u32 *)((u8 *)p0 + 0x8) = (*(u32 *)((u8 *)p0 + 0x8) + 0x1);
}

s32 FIFOGetFirst(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    if (t0 != 0) {
        s32 t1 = *(u32 *)((u8 *)t0 + 0x24);
        *(u32 *)p0 = t1;
        if (t1 == 0) {
            *(u32 *)((u8 *)p0 + 0x4) = 0;
        }
        *(u32 *)((u8 *)p0 + 0x8) = (*(u32 *)((u8 *)p0 + 0x8) - 0x1);
    }
    return t0;
}

BOOL FIFORemove(UnkList_020b217c *list, _SBServer *item) {
    _SBServer *p;
    _SBServer *prev = 0;
    for (p = list->head; p != 0; p = p->next) {
        if (p == item) {
            if (prev != 0) {
                prev->next = p->next;
            }
            if (list->head == p) {
                list->head = p->next;
            }
            if (list->tail == p) {
                list->tail = prev;
            }
            list->count--;
            return TRUE;
        }
        prev = p;
    }
    return FALSE;
}

void FIFOClear(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
}

static inline void CP4(void *d, const void *s) {
    u8 *dd = (u8 *)d;
    const u8 *ss = (const u8 *)s;
    dd[0] = ss[0];
    dd[1] = ss[1];
    dd[2] = ss[2];
    dd[3] = ss[3];
}

#define HTONL(x) ((u8)((x) >> 24) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000))

void QEStartQuery(UnkCtx_020b21c4 *c, UnkPkt_020b21c4 *p) {
    u8 buf[0x100];
    SOCSockAddrIn sa;
    u32 id;
    BOOL sent;
    s32 len;
    s32 n;
    s32 i;

    sa.family = 2;
    sent = FALSE;
    n = 0;
    p->time = current_time();
    if (!(p->flags & 0x20)) {
        if (c->state == 1) {
            if (p->flags & 0x80) {
                buf[0] = 0xfe;
                buf[1] = 0xfd;
                buf[2] = 9;
                CP4(buf + 3, &p->time);
                len = 7;
            } else {
                id = HTONL(p->id);
                buf[0] = 0xfe;
                buf[1] = 0xfd;
                buf[2] = 0;
                CP4(buf + 3, &p->time);
                n += 7;
                if (id != 0) {
                    CP4(buf + n, &id);
                    n += 4;
                }
                if (p->flags & 4) {
                    buf[n++] = c->namelen;
                    for (i = 0; i < c->namelen; i++) {
                        buf[n++] = c->name[i];
                    }
                    buf[n] = 0;
                    buf[(u32)(n + 1)] = 0;
                    len = n + 2;
                } else {
                    buf[n] = 0xff;
                    buf[(u32)(n + 1)] = 0xff;
                    buf[(u32)(n + 2)] = 0xff;
                    buf[(u32)(n + 3)] = 1;
                    len = n + 4;
                }
            }
        } else if (p->flags & 4) {
            __memcpy(buf, &data_02113598, 13);
            len = 13;
        } else {
            __memcpy(buf, &data_021135a8, 8);
            len = 8;
        }
        if (p->addr == c->addr && (p->flags2 & 2)) {
            sa.addr = p->addr2;
            sa.port = p->port2;
        } else {
            sa.addr = p->addr;
            sa.port = p->port;
        }
        sendto(c->sock, buf, len, 0, &sa, 8);
        sent = TRUE;
    }
    if (sent) {
        FIFOAddRear(c->list, (u8 *)p);
        return;
    }
    p->time = 0;
}

void SBQueryEngineInit(SBQueryEngine *c, u32 a, u32 b, s32 flag, u32 e, u32 f) {
    if (flag == 0 && __GSIACResult != 1) {
        return;
    }
    SocketStartUp();
    c->ListCallback = e;
    c->queryversion = b;
    c->instance = (void *)f;
    c->maxupdates = a;
    c->numserverkeys = 0;
    c->mypublicip = 0;
    c->querysock = ((s32 (*)(s32, s32, s32))socket)(2, 2, 0);
    FIFOClear(((u8 *)&c->pendinglist));
    FIFOClear(((u8 *)&c->querylist));
}

void SBQueryEngineSetPublicIP(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x28) = p1;
}

void SBEngineHaltUpdates(s32 p0) {
    FIFOClear(((u8 *)p0 + 0x14));
    FIFOClear(((u8 *)p0 + 0x8));
}

void SBEngineCleanup(u8 *p0) {
    ((s32 (*)())closesocket)(*(u32 *)((u8 *)p0 + 0x20));
    *(u32 *)((u8 *)p0 + 0x20) = -1;
    FIFOClear(((u8 *)p0 + 0x14));
    FIFOClear(((u8 *)p0 + 0x8));
}

void SBQueryEngineUpdateServer(SBQueryEngine *m, _SBServer *p, BOOL front, u32 kind, BOOL flag) {
    p->state &= 0x43;
    p->splitResponseBitmap = 0;
    p->querychallenge = 0;
    if (kind == 2) {
        return;
    }
    if (kind == 0) {
        p->state |= 4;
    } else if (kind == 1) {
        p->state |= 8;
    } else if (kind == 2) {
        p->state |= 0x20;
    } else {
        return;
    }
    if (flag && kind <= 1) {
        p->state |= 0x80;
    }
    if (m->querylist.count < m->maxupdates) {
        QEStartQuery((UnkCtx_020b21c4 *)m, (UnkPkt_020b21c4 *)p);
    } else if (front) {
        FIFOAddFront(((u8 *)&m->pendinglist), (u8 *)p);
    } else {
        FIFOAddRear(((u8 *)&m->pendinglist), (u8 *)p);
    }
}

void ParseSingleQR2Reply(UnkCtx_020b2458 *c, _SBServer *k, const s8 *buf, s32 len) {
    s32 i;
    s32 n;
    if (buf[0] != 0 && buf[0] != 9) {
        return;
    }
    len -= 5;
    buf += 5;
    if (k->state & 0x80) {
        k->state &= 0x7f;
        if (len > 0) {
            k->querychallenge = ((s32 (*)(const s8 *))atoi)(buf);
            FIFORemove((UnkList_020b217c *)c->list, k);
            QEStartQuery((UnkCtx_020b21c4 *)c, (UnkPkt_020b21c4 *)k);
            c->cb(c, 3, k, c->cbArg);
            return;
        }
    } else if (k->state & 4) {
        for (i = 0; i < c->count; i++) {
            n = NTSLengthSB(buf, len);
            if (n < 0) {
                break;
            }
            if (qr2_internal_is_master_only_key(qr2_registered_key_list[c->ids[i]]) == 0) {
                SBServerAddKeyValue((UnkStruct_020b2864 *)k, (u32)qr2_registered_key_list[c->ids[i]], (u32)buf);
            }
            buf += n;
            len -= n;
        }
        k->state |= 0x41;
    } else {
        if (buf[0] != 0 && strncmp(data_021135b4, buf, 8) == 0) {
            SBServerParseQR2FullKeysSplit(k, buf, len);
            if (k->splitResponseBitmap != 0xff) {
                return;
            }
            k->state |= 0x43;
        } else {
            SBServerParseQR2FullKeysSingle(k, buf, len);
            k->state |= 0x43;
        }
    }
    k->state &= 0xf3;
    k->updatetime = current_time() - k->updatetime;
    FIFORemove((UnkList_020b217c *)c->list, k);
    c->cb(c, 0, k, c->cbArg);
}

void ParseSingleGOAReply(u8 *p0, u8 *p1, s32 p2) {
    s32 t0 = (s32)strstr((const char *)p2, data_021135c0);
    s32 v1 = 1;
    if (t0 == 0) {
        v1 = 0;
    }
    SBServerParseKeyVals(p1, (char *)p2);
    if (v1 != 0) {
        s32 t2 = *(u8 *)((u8 *)p1 + 0x14);
        s32 v3 = 4;
        if ((4 & *(u8 *)((u8 *)p1 + 0x14)) != 0) {
            v3 = 0x41;
        } else {
            v3 = 0x42;
        }
        *(u8 *)((u8 *)p1 + 0x14) = (v3 | t2);
        s32 t4 = *(u8 *)((u8 *)p1 + 0x14);
        s32 t5 = (0xf3 & *(u8 *)((u8 *)p1 + 0x14));
        *(u8 *)((u8 *)p1 + 0x14) = t5;
        s32 t6 = ((s32 (*)())current_time)(t5, t4);
        *(u32 *)((u8 *)p1 + 0x1c) = (t6 - *(u32 *)((u8 *)p1 + 0x1c));
        FIFORemove((UnkList_020b217c *)((u8 *)p0 + 0x8), (_SBServer *)p1);
        ((s32 (*)())*(u32 *)((u8 *)p0 + 0x44))(p0, 0, p1, *(u32 *)((u8 *)p0 + 0x48));
    }
}

s32 ParseSingleICMPReply(void) {
    return 1;
}

void ProcessIncomingReplies(UnkStruct_020b25f0 *c, BOOL listen) {
    char buf[0x800];
    SOCSockAddrIn from;
    s32 fromlen = 8;
    s32 sock = 0;
    s32 n;
    _SBServer *r;

    if (!listen) {
        sock = c->f20;
    }
    while (CanReceiveOnSocket(sock)) {
        n = recvfrom(sock, buf, 0x7ff, 0, &from, &fromlen);
        if (n == -1) {
            break;
        }
        buf[n] = 0;
        for (r = c->f8; r != NULL; r = r->next) {
            if ((listen && (r->flags & 8) && r->icmpip == from.addr) ||
                (r->publicip == from.addr && (r->publicport == from.port || listen)) ||
                (r->publicip == c->f28 && (r->flags & 2) && r->privateip == from.addr && r->privateport == from.port)) {
                if (listen) {
                    if (((BOOL (*)(UnkStruct_020b25f0 *, _SBServer *, char *, s32))ParseSingleICMPReply)(c, r, buf, n)) {
                        break;
                    }
                } else {
                    if (c->f0 == 1) {
                        ParseSingleQR2Reply((UnkCtx_020b2458 *)c, r, buf, n);
                    } else {
                        ((void (*)(UnkStruct_020b25f0 *, _SBServer *, char *, s32))ParseSingleGOAReply)(c, r, buf, n);
                    }
                    break;
                }
            }
        }
    }
}

void TimeoutOldQueries(UnkMgr_020b26e8 *m) {
    u32 now = current_time();
    UnkPkt_020b26e8 *p;
    for (p = m->head; p != 0; p = m->head) {
        if (now <= p->time + 2500) {
            return;
        }
        p->flags |= 0x10;
        m->head->time = 2500;
        m->head->flags &= 0xd3;
        m->cb(m, 1, m->head, m->arg);
        FIFOGetFirst((u8 *)&m->head);
    }
}

void QueueNextQueries(SBQueryEngine *m) {
    while (m->querylist.count < m->maxupdates && m->pendinglist.count > 0) {
        QEStartQuery((UnkCtx_020b21c4 *)m, (UnkPkt_020b21c4 *)FIFOGetFirst(((u8 *)&m->pendinglist)));
    }
}

void SBQueryEngineThink(SBQueryEngine *m) {
    if (m->querylist.count == 0) {
        return;
    }
    ProcessIncomingReplies((UnkStruct_020b25f0 *)m, 0);
    TimeoutOldQueries((UnkMgr_020b26e8 *)m);
    if (m->pendinglist.count > 0) {
        QueueNextQueries(m);
    }
    if (m->querylist.count == 0) {
        m->ListCallback(m, 2, 0, m->instance);
    }
}

void SBQueryEngineAddQueryKey(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x40);
    if (t0 < 0x14) {
        *(u32 *)((u8 *)p0 + 0x40) = (t0 + 0x1);
        *(u8 *)(((s32)p0 + t0) + 0x2c) = p1;
    }
}

void SBQueryEngineRemoveServerFromFIFOs(s32 p0, s32 p1) {
    s32 t0 = ((s32 (*)())FIFORemove)(((u8 *)p0 + 0x8));
    if (t0 == 0) {
        ((s32 (*)())FIFORemove)(((u8 *)p0 + 0x14), p1);
    }
}

#pragma thumb reset

