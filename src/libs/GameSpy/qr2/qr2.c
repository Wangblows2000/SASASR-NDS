#include <nitro/types.h>
#include "libs/GameSpy/qr2/qr2.h"
#include "libs/DWC/aoss/aoss.h"
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/qr2/qr2regkeys.h"
#include "libs/GameSpy/types.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/rand.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/NitroSDK/std/std_sscanf.h"
#include "libs/NitroWiFi/SOC/soc.h"

typedef struct InAddr_020b0fd4 InAddr_020b0fd4;
typedef struct UnkAddr_020b0d0c UnkAddr_020b0d0c;
typedef struct UnkHost_020b0d0c UnkHost_020b0d0c;

struct UnkAddr_020b0d0c {
    u8 b[4];
};

struct UnkHost_020b0d0c {
    u8 pad[0xc];
    UnkAddr_020b0d0c **list;
};

struct InAddr_020b0fd4 { u32 addr; };

#pragma thumb on

s32 qr2_init_socketA(Obj_020b0784 **pp, s32 a1, s32 a2, const char *name, const char *key,
                  s32 s1, s32 s2, s32 s3, s32 s4, s32 s5, s32 s6, s32 s7, s32 s8, s32 s9) {
    char host[0x40];
    char c;
    s32 r;
    s32 i;
    Obj_020b0784 *o;

    gsDebugFormat(3, 4, 0x40, data_021128b0);
    if (pp == NULL) {
        o = &static_rec;
    } else {
        o = ((void * (*)(u32))gsimalloc)(sizeof(Obj_020b0784));
        *pp = o;
    }
    srand(current_time());
    strcpy(o->name, name);
    strcpy(o->key, key);
    o->fc0 = a2;
    o->fac = 0;
    o->fb0 = 0;
    o->f0 = a1;
    o->fb8 = 1;
    o->f10c = s9;
    o->f88 = s3;
    o->f8c = s4;
    o->f90 = s5;
    o->f94 = s6;
    o->f98 = s7;
    o->f9c = s8;
    o->fa0 = 0;
    o->fa4 = 0;
    o->fd4 = 0;
    o->fbc = s1;
    o->fc4 = 0;
    o->fc8 = s2;
    o->f104 = 0;
    o->f108 = 0;
    o->fa8 = 0;
    o->fb4 = 0;
    o->f110 = 0;
    for (i = 0; i < 4; i++)
        o->rnd[i] = rand() % 0xff;
    for (i = 0; i < 10; i++)
        o->fd8[i] = -1;
    o->f100 = 0;
    ((void * (*)(void *, s32, u32))memset)(o->tab, 0, sizeof(o->tab));
    enum_local_ips();
    if (s1 != 0) {
        c = qr2_hostname[0];
        if (c == 0)
            OS_SPrintf(host, data_021128c4, name);
        r = get_sockaddrin_qr2(c != 0 ? (char *)qr2_hostname : host, 0x6cfc, (qr2_ipverify_info_s *)o->fcc, 0);
        if (r == 1)
            gsDebugFormat(3, 0, 0x10, data_021128e4, c != 0 ? (char *)qr2_hostname : host,
                          ((char * (*)(u32))SOC_InetNtoA)(o->ip));
        else
            gsDebugFormat(3, 0, 1, data_021128f8, c != 0 ? (char *)qr2_hostname : host);
    } else {
        r = 1;
    }
    if (r == 0) {
        gsDebugFormat(3, 4, 1, data_02112918);
        return 3;
    }
    return 0;
}

void qr2_register_natneg_callback(s32 p0, s32 p1) {
    gsDebugFormat(3, 4, 0x40, data_02112948);
    s32 v0 = (s32)p0;
    if ((s32)p0 == 0) {
        v0 = *(u32 *)current_rec;
    }
    *(u32 *)(v0 + 0xa0) = p1;
}

void qr2_register_clientmessage_callback(s32 p0, s32 p1) {
    gsDebugFormat(3, 4, 0x40, data_0211296c);
    s32 v0 = (s32)p0;
    if ((s32)p0 == 0) {
        v0 = *(u32 *)current_rec;
    }
    *(u32 *)(v0 + 0xa4) = p1;
}

void qr2_register_publicaddress_callback(s32 p0, s32 p1) {
    gsDebugFormat(3, 4, 0x40, data_02112994);
    s32 v0 = (s32)p0;
    if ((s32)p0 == 0) {
        v0 = *(u32 *)current_rec;
    }
    *(u32 *)(v0 + 0xa8) = p1;
}

void qr2_think(s32 p0) {
    s32 v0 = (s32)p0;
    if ((s32)p0 == 0) {
        v0 = *(u32 *)current_rec;
    }
    if (*(u32 *)(v0 + 0xbc) != 0) {
        qr2_check_send_heartbeat((UnkStruct_020b0a9c *)v0);
    }
    qr2_check_queries((UnkStruct_020b09f4 *)v0);
    qr2_expire_ip_verify((UnkStruct_020b185c *)v0);
}

void qr2_check_queries(UnkStruct_020b09f4 *c) {
    SOCSockAddrIn from;
    s32 fromlen;
    s32 n;
    fromlen = 8;
    if (c->fc4 == 0 || !CanReceiveOnSocket(c->sock)) {
        return;
    }
    do {
        n = recvfrom(c->sock, sRecvBuffer_qr2, 0xff, 0, &from, &fromlen);
        if (n != -1) {
            sRecvBuffer_qr2[n] = 0;
            gsDebugFormat(3, 0, 0x10, data_021129bc, n);
            gsDebugBinary(3, 0, 0x20, sRecvBuffer_qr2, n);
            qr2_parse_queryA((UnkStruct_020b1890 *)c, sRecvBuffer_qr2, n, &from);
        } else if (n == 0) {
            gsDebugFormat(3, 0, 0x10, data_021129e0, n);
        } else {
            gsDebugFormat(3, 0, 0x10, data_02112a20, n);
        }
    } while (CanReceiveOnSocket(c->sock));
}

void qr2_check_send_heartbeat(UnkStruct_020b0a9c *c) {
    u32 now = ((u32 (*)(void))current_time)();

    if (c->sock == -1) {
        gsDebugFormat(3, 0, 2, data_02112a5c);
        return;
    }
    if (c->fb8 > 0 && now - c->fac > 10000) {
        if (c->fb8 >= 4) {
            gsDebugFormat(3, 0, 1, data_02112a70);
            c->fb8 = 0;
            c->f9c(5, data_02112ab0, c->f10c);
            return;
        }
        send_heartbeat((UnkStruct_020b1c98 *)c, 3);
        c->fb8++;
    } else if (c->fb4 != 0 && now - c->fac > 10000) {
        send_heartbeat((UnkStruct_020b1c98 *)c, 1);
    } else if (now - c->fac > 60000 || c->fac == 0 || now < c->fac) {
        send_heartbeat((UnkStruct_020b1c98 *)c, 0);
    }
    if (((u32 (*)(void))current_time)() - c->fb0 > 20000) {
        send_keepalive((UnkStruct_020b1c1c *)c);
    }
}

void qr2_send_statechanged(UnkStruct_020b0b84 *c) {
    gsDebugFormat(3, 4, 0x40, data_02112ae8);
    if (c == 0) {
        c = (*(UnkStruct_020b0b84 * *)current_rec);
    }
    if (c->fbc == 0) {
        gsDebugFormat(3, 4, 4, data_02112b04);
        return;
    }
    if (((u32 (*)(void))current_time)() - c->fac < 10000) {
        gsDebugFormat(3, 4, 8, data_02112b3c);
        c->fb4 = 1;
    } else {
        send_heartbeat((UnkStruct_020b1c98 *)c, 1);
        c->fb4 = 0;
    }
}

void qr2_shutdown(s32 p0) {
    gsDebugFormat(3, 0, 0x40, data_02112b6c);
    s32 v0 = (s32)p0;
    if ((s32)p0 == 0) {
        v0 = *(u32 *)current_rec;
    }
    if (*(u32 *)(v0 + 0xbc) != 0) {
        send_heartbeat((UnkStruct_020b1c98 *)v0, 2);
    }
    s32 t1 = *(u32 *)v0;
    if (t1 != -1) {
        s32 t2 = *(u32 *)(v0 + 0xc4);
        if (t2 != 0) {
            ((s32 (*)())closesocket)(t1, t2);
        }
    }
    *(u32 *)v0 = -1;
    *(u32 *)(v0 + 0xac) = 0;
    s32 t3 = *(u32 *)(v0 + 0xc4);
    if (t3 != 0) {
        ((s32 (*)())SocketShutDown)(t3, 0);
    }
    if (v0 != (s32)((u8 *)&static_rec)) {
        gsifree(v0);
    }
}

BOOL qr2_keybuffer_add(qr2_keybuffer_s *b, s32 v) {
    s32 n = b->numkeys;
    if (n >= 0xfe) {
        return FALSE;
    }
    if (v < 1 || v > 0xfe) {
        return FALSE;
    }
    b->numkeys = n + 1;
    b->keys[n] = v;
    return TRUE;
}

void qr2_buffer_add_int(void *b, s32 v) {
    char tmp[0x14];
    OS_SPrintf(tmp, data_02112b80, v);
    qr2_buffer_addA(b, tmp);
}

BOOL qr2_buffer_addA(qr2_buffer_s *b, const char *s) {
    s32 n = strlen(s) + 1;
    s32 rem = 0x578 - b->len;
    if (n > rem) {
        n = rem;
    }
    if (n <= 0) {
        return FALSE;
    }
    memcpy(b->buffer + b->len, s, n);
    b->len += n;
    b->buffer[(u32)(b->len - 1)] = 0;
    return TRUE;
}

void enum_local_ips(void) {
    UnkHost_020b0d0c *h = (UnkHost_020b0d0c *)getlocalhost();
    if (h == 0) {
        return;
    }
    for (num_local_ips = 0; num_local_ips < 5; num_local_ips++) {
        if (h->list[num_local_ips] == 0) {
            break;
        }
        {
            u8 *s = h->list[num_local_ips]->b;
            u8 *d = ((UnkAddr_020b0d0c *)local_ip_list)[num_local_ips].b;
            d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3];
        }
    }
}

static inline u16 HtoNs_020b0d4c(u16 v) {
    return ((v >> 8) & 0xff) | ((v << 8) & 0xff00);
}

BOOL get_sockaddrin_qr2(const char *name, s32 port, qr2_ipverify_info_s *sa, UnkHost_020b0d4c **out) {
    UnkHost_020b0d4c *h = 0;
    sa->addr.family = 2;
    sa->addr.port = HtoNs_020b0d4c(port);
    if (name == 0) {
        sa->addr.addr = 0;
    } else {
        sa->addr.addr = inet_addr(name);
    }
    if (sa->addr.addr == (u32)-1 && strcmp(name, data_02112b84) != 0) {
        h = (UnkHost_020b0d4c *)SOC_GetHostByName(name);
        if (h == 0) {
            return FALSE;
        }
        sa->addr.addr = *h->list[0];
    }
    if (out != 0) {
        *out = h;
    }
    return TRUE;
}

void swap_byte_qr2(u8 *p0, u8 *p1) {
    s32 t0 = *(u8 *)p0;
    *(u8 *)p0 = *(u8 *)p1;
    *(u8 *)p1 = t0;
}

u8 encode_ct(u32 v) {
    if (v < 26) {
        return v + 'A';
    }
    if (v < 52) {
        return v + ('a' - 26);
    }
    if (v < 62) {
        return v - 4;
    }
    if (v == 62) {
        return '+';
    }
    if (v == 63) {
        return '/';
    }
    return 0;
}

void gs_encode(const u8 *src, s32 len, u8 *dst) {
    u8 in[3];
    u8 out[4];
    s32 i = 0;
    s32 j;
    while (i < len) {
        for (j = 0; j <= 2; j++, i++) {
            if (i < len) {
                in[j] = *src++;
            } else {
                in[j] = 0;
            }
        }
        out[0] = in[0] >> 2;
        out[1] = ((in[0] & 3) << 4) + (in[1] >> 4);
        out[2] = ((in[1] & 0xf) << 2) + (in[2] >> 6);
        out[3] = in[2] & 0x3f;
        for (j = 0; j <= 3; j++) {
            *dst++ = encode_ct(out[j]);
        }
    }
    *dst = 0;
}

void gs_encrypt(const u8 *key, s32 keylen, u8 *data, s32 len) {
    u8 s[256];
    s16 i;
    u8 k;
    u8 j;

    for (i = 0; i < 256; i++) {
        s[i] = i;
    }
    k = 0;
    j = 0;
    for (i = 0; i < 256; i++) {
        j = (j + (s[i] + key[k])) % 256;
        k = (k + 1) % keylen;
        swap_byte_qr2(&s[i], &s[j]);
    }
    k = 0;
    j = 0;
    for (i = 0; i < len; i++) {
        k = (k + data[i] + 1) % 256;
        j = (s[k] + j) % 256;
        swap_byte_qr2(&s[k], &s[j]);
        data[i] ^= s[(u8)((s[k] + s[j]) % 256)];
    }
}

void qr2_write_packet_header(u8 *p0, s32 p1, u8 *p2) {
    *(u8 *)p0 = p1;
    *(u8 *)((u8 *)p0 + 0x1) = *(u8 *)p2;
    *(u8 *)((u8 *)p0 + 0x2) = *(u8 *)((u8 *)p2 + 0x1);
    *(u8 *)((u8 *)p0 + 0x3) = *(u8 *)((u8 *)p2 + 0x2);
    *(u8 *)((u8 *)p0 + 0x4) = *(u8 *)((u8 *)p2 + 0x3);
    *(u32 *)((u8 *)p0 + 0x578) = 5;
}

void compute_challenge_response(UnkStruct_020b0f74_ctx *ctx, qr2_buffer_s *b, const s8 *str, s32 len) {
    char tmp[0x44];
    if (len < 1 || len > 0x41 || str[(u32)(len - 1)] != 0) {
        return;
    }
    strcpy(tmp, (const char *)str);
    gs_encrypt(ctx->key, strlen(ctx->key), tmp, len - 1);
    gs_encode((u8 *)tmp, len - 1, (u8 *)b->buffer + b->len);
    b->len += strlen(b->buffer + b->len) + 1;
}

static inline InAddr_020b0fd4 MkAddr_020b0fd4(u32 v) {
    InAddr_020b0fd4 a;
    a.addr = v;
    return a;
}

void handle_public_address(UnkStruct_020b0fd4 *c, const char *str) {
    u32 ip;
    s32 p;
    u16 port;
    STD_TSScanf((char *)str, data_02112b94, &ip, &p);
    port = p;
    ip = (u8)(ip >> 24) | ((ip >> 8) & 0xff00) | ((ip << 8) & 0xff0000) | ((ip << 24) & 0xff000000);
    if (ip != 0 && port != 0) {
        gsDebugFormat(3, 0, 8, data_02112ba0, ((char * (*)(InAddr_020b0fd4))SOC_InetNtoA)(MkAddr_020b0fd4(ip)), port);
        if (c->ip != ip || c->port != port) {
            c->ip = ip;
            c->port = port;
            c->cb(ip, port, c->arg);
        }
    }
}

#define SWAP16(x) ((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00))

void qr_build_partial_query_reply(qr2_implementation_s *o, qr2_buffer_s *buf, s32 type, s32 nkeys, u8 *keys) {
    qr2_keybuffer_s kl;
    u16 tmp;
    s32 n;
    s32 j;
    s32 saved;
    s32 i;
    char *s;

    kl.numkeys = 0;
    if (nkeys == 0)
        return;
    if (type == 1 || type == 2) {
        if ((u32)(0x578 - buf->len) < 2)
            return;
        n = o->playerteam_count_callback(type, o->udata);
        tmp = SWAP16((u16)n);
        {
            u8 *dst;
            u8 *src;
            dst = &((u8 *)&buf->buffer)[buf->len];
            src = (u8 *)&tmp;
            dst[0] = src[0];
            dst[1] = src[1];
        }
        buf->len += 2;
    } else {
        n = 1;
    }
    if (nkeys == 0xff) {
        o->key_list_callback(type, &kl, o->udata);
        for (i = 0; i < kl.numkeys; i++) {
            s = qr2_registered_key_list[kl.keys[i]];
            if (s == NULL)
                s = data_02112bc4;
            qr2_buffer_addA(buf, s);
            if (type == 0) {
                saved = buf->len;
                o->server_key_callback(kl.keys[i], buf, o->udata);
                if (saved == buf->len)
                    qr2_buffer_addA(buf, data_02112bcc);
            }
        }
        if (0x578 - buf->len < 1)
            return;
        ((u8 *)&buf->buffer)[buf->len++] = 0;
        nkeys = kl.numkeys;
        keys = kl.keys;
        if (type == 0)
            return;
    }
    for (j = 0; j < n; j++) {
        for (i = 0; i < nkeys; i++) {
            saved = buf->len;
            if (type == 0)
                o->server_key_callback(keys[i], buf, o->udata);
            else if (type == 1)
                o->player_key_callback(keys[i], j, buf, o->udata);
            else if (type == 2)
                o->team_key_callback(keys[i], j, buf, o->udata);
            if (saved == buf->len)
                qr2_buffer_addA(buf, data_02112bcc);
        }
    }
}

void qr_build_query_reply(void *a, void *b, s32 c0, s32 d0, s32 c1, s32 d1, s32 c2, s32 d2) {
    qr_build_partial_query_reply(a, b, 0, c0, (u8 *)d0);
    qr_build_partial_query_reply(a, b, 1, c1, (u8 *)d1);
    qr_build_partial_query_reply(a, b, 2, c2, (u8 *)d2);
}

BOOL qr_build_split_query_reply(Obj_020b123c *o, Buf_020b123c *buf, qr2_splitquery_progress_t *st) {
    s32 k;
    s32 pos;

    if (st->mCurKeyType >= 3)
        return FALSE;
    if (0x578 - buf->len < 0x20)
        return FALSE;
    qr2_buffer_addA((qr2_buffer_s *)buf, data_02112bd0);
    pos = buf->len++;
    buf->data[pos] = st->mCurPacketNum++;
    while (st->mCurKeyType < 3) {
        if (st->mKeyBuffer.numkeys == 0)
            o->keyList(((volatile qr2_splitquery_progress_t *)st)->mCurKeyType, &st->mKeyBuffer, o->ud);
        if (st->mCurSubCount == 0 && st->mCurKeyType != 0)
            st->mCurSubCount = o->count(st->mCurKeyType, o->ud);
        if (0x578 - buf->len < 0x64)
            return TRUE;
        buf->data[buf->len++] = st->mCurKeyType;
        for (; st->mCurKeyIndex < st->mKeyBuffer.numkeys; st->mCurKeyIndex++, st->mCurSubIndex = 0) {
            k = st->mKeyBuffer.keys[st->mCurKeyIndex];
            if (!qr2_buffer_addA((qr2_buffer_s *)buf, qr2_registered_key_list[k]))
                return TRUE;
            if (st->mCurKeyType == 0) {
                o->serverKey(k, buf, o->ud);
                if (0x578 - buf->len < 1)
                    return TRUE;
            } else {
                if (0x578 - buf->len < 1)
                    return TRUE;
                buf->data[buf->len++] = st->mCurSubIndex;
                for (; st->mCurSubIndex < st->mCurSubCount; st->mCurSubIndex++) {
                    if (st->mCurKeyType == 1)
                        o->playerKey(k, st->mCurSubIndex, buf, o->ud);
                    else if (st->mCurKeyType == 2)
                        o->teamKey(k, st->mCurSubIndex, buf, o->ud);
                    if (0x578 - buf->len < 1)
                        return TRUE;
                }
                if (0x578 - buf->len > 0)
                    buf->data[buf->len++] = 0;
            }
        }
        if (0x578 - buf->len > 0)
            buf->data[buf->len++] = 0;
        st->mCurKeyType++;
        st->mCurKeyIndex = 0;
        st->mCurSubCount = 0;
        st->mCurSubIndex = 0;
        st->mKeyBuffer.numkeys = 0;
    }
    buf->data[pos] |= 0x80;
    return TRUE;
}

void qr_process_query(Obj_020b1444 *o, qr2_buffer_s *buf, u8 *data, s32 len, void *from) {
    qr2_splitquery_progress_t st;
    u8 n0;
    u8 n1;
    u8 *p0;
    u8 *p1;
    u8 *p2;
    u8 n2;
    u8 flags;

    flags = 0;
    p0 = NULL;
    p1 = NULL;
    p2 = NULL;
    if (len < 3) {
        gsDebugFormat(3, 0, 2, data_02112bdc, len);
        return;
    }
    n0 = *data++;
    len--;
    if (n0 != 0 && n0 != 0xff) {
        p0 = data;
        data += n0;
        len -= n0;
    }
    if (len < 2) {
        gsDebugFormat(3, 0, 2, data_02112c18, len);
        return;
    }
    n1 = *data++;
    len--;
    if (n1 != 0 && n1 != 0xff) {
        p1 = data;
        data += n1;
        len -= n1;
    }
    if (len < 1) {
        gsDebugFormat(3, 0, 2, data_02112c54, len);
        return;
    }
    n2 = *data++;
    len--;
    if (n2 != 0 && n2 != 0xff) {
        p2 = data;
        data += n2;
        len -= n2;
    }
    if (len < 0) {
        gsDebugFormat(3, 0, 2, data_02112c90, len);
        return;
    }
    if (len > 0)
        flags = *data;
    if ((flags & 1) == 1) {
        st.mCurPacketNum = 0;
        st.mCurKeyType = 0;
        st.mCurKeyIndex = 0;
        st.mCurSubCount = 0;
        st.mCurSubIndex = 0;
        st.mKeyBuffer.numkeys = 0;
        gsDebugFormat(3, 0, 0x10, data_02112ccc);
        while (qr_build_split_query_reply((Obj_020b123c *)o, (Buf_020b123c *)buf, &st) == TRUE) {
            sendto(o->sock, buf, buf->len, 0, from, 8);
            buf->len = 5;
            if (st.mCurPacketNum > 7)
                return;
        }
        gsDebugFormat(3, 0, 0x10, data_02112cfc, st.mCurPacketNum);
        return;
    }
    gsDebugFormat(3, 0, 0x10, data_02112d28);
    qr_build_query_reply(o, buf, n0, (s32)p0, n1, (s32)p1, n2, (s32)p2);
    sendto(o->sock, buf, buf->len, 0, from, 8);
}

#define HTONL(x) ((u8)((x) >> 24) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000))

void qr_process_client_message(UnkStruct_020b15c8 *c, u8 *buf, s32 len) {
    UnkMagic_020b15c8 magic = kNatNegMagic_qr2;
    u32 v;
    BOOL ok = TRUE;
    u8 *m = magic.b;
    s32 i;

    gsDebugFormat(3, 4, 8, data_02112d50);
    if (len >= 10) {
        for (i = 0; i < 6; i++) {
            if (m[i] != buf[i]) {
                ok = FALSE;
                break;
            }
        }
    } else {
        ok = FALSE;
    }
    if (ok) {
        {
            u8 *d = (u8 *)&v;
            d[0] = buf[6];
            d[1] = buf[7];
            d[2] = buf[8];
            d[3] = buf[9];
        }
        if (c->fa0 != NULL) {
            c->fa0(HTONL(v), c->f10c);
        }
    } else {
        if (c->fa4 != NULL) {
            c->fa4(buf, len, c->f10c);
        }
    }
}

BOOL qr_got_recent_message(UnkStruct_020b168c *c, s32 v) {
    s32 i;
    for (i = 0; i < 10; i++) {
        if (v == c->hist[i]) {
            return TRUE;
        }
    }
    i = (c->idx + 1) % 10;
    c->idx = i;
    c->hist[i] = v;
    return FALSE;
}

BOOL qr2_process_ip_verify(UnkStruct_020b16c8 *c, s32 a1, SOCKADDR_IN *from) {
    s32 i = 0;
    u32 now = current_time();
    s32 slot = -1;
    s32 count = 0;

    if (!(c->flags & 0x80)) {
        qr2_buffer_add_int((void *)a1, 0);
        return TRUE;
    }
    for (; i < 200; i++) {
        if (slot == -1 && c->e[i].addr.addr == 0) {
            slot = i;
        }
        if (from->addr == c->e[i].addr.addr && from->port == c->e[i].addr.port) {
            count++;
        }
    }
    if (count > 5) {
        return FALSE;
    }
    if (slot == -1) {
        return FALSE;
    }
    c->e[slot].addr = *from;
    c->e[slot].challenge = HTONL((u32)((rand() << 16) | rand()));
    c->e[slot].createtime = now;
    qr2_buffer_add_int((void *)a1, c->e[slot].challenge);
    return TRUE;
}

BOOL qr2_check_ip_verify(UnkStruct_020b180c *c, SOCKADDR_IN *sa, u32 id) {
    s32 i;
    for (i = 0; i < 200; i++) {
        if (sa->addr == c->tab[i].addr.addr && sa->port == c->tab[i].addr.port && id == c->tab[i].challenge) {
            c->tab[i].addr.addr = 0;
            c->tab[i].addr.port = 0;
            return TRUE;
        }
    }
    return FALSE;
}

void qr2_expire_ip_verify(UnkStruct_020b185c *c) {
    s32 i = 0;
    u32 now = current_time();
    for (; i < 200; i++) {
        if (c->tab[i].addr.addr != 0 && now - c->tab[i].createtime > 4000) {
            c->tab[i].addr.addr = 0;
        }
    }
}

void qr2_parse_queryA(UnkStruct_020b1890 *c, char *pkt, s32 len, void *from) {
    qr2_buffer_s out;
    s32 id;
    s32 val;
    s32 type;
    char *data;
    char *key;
    s32 i;
    u32 v;
    char *end;

    out.len = 0;
    gsDebugFormat(3, 0, 0x40, data_02112d6c);
    if (c == NULL) {
        c = (*(UnkStruct_020b1890 * *)current_rec);
    }
    if (pkt[0] == ';') {
        if (c->rawcb != NULL) {
            gsDebugFormat(3, 0, 8, data_02112d84);
            c->rawcb(pkt, len, from);
            return;
        }
        gsDebugFormat(3, 0, 2, data_02112dac);
        return;
    }
    if (len < 7 || (u8)pkt[0] != 0xfe || (u8)pkt[1] != 0xfd) {
        return;
    }
    if (c->fb8 > 0) {
        c->fb8 = 0;
    }
    type = pkt[2];
    key = pkt + 3;
    data = pkt + 7;
    len -= 7;
    qr2_write_packet_header((u8 *)&out, type, key);
    switch (type) {
    case 9:
        gsDebugFormat(3, 0, 8, data_02112de8);
        if (qr2_process_ip_verify((UnkStruct_020b16c8 *)c, (s32)&out, from)) {
            break;
        }
        return;
    case 0:
        gsDebugFormat(3, 0, 8, data_02112e10);
        if ((c->flags & 0x80) == 0x80) {
            if (len < 4) {
                return;
            }
            v = *(u32 *)data;
            data += 4;
            len -= 4;
            if (!qr2_check_ip_verify((UnkStruct_020b180c *)c, from, HTONL(v))) {
                return;
            }
        }
        qr_process_query((Obj_020b1444 *)c, &out, data, len, from);
        return;
    case 1:
        gsDebugFormat(3, 0, 8, data_02112e2c);
        for (i = 0; i < 4; i++) {
            if (key[i] != c->key[i]) {
                return;
            }
        }
        if (len >= 15) {
            end = data + len;
            STD_TSScanf(end - 15, data_02112e4c, &val);
            c->flags = val;
            gsDebugFormat(3, 4, 8, data_02112e54, c->flags);
            if (c->fa8) {
                handle_public_address((UnkStruct_020b0fd4 *)c, end - 13);
            } else {
                gsDebugFormat(3, 0, 8, data_02112e74);
            }
        }
        compute_challenge_response((UnkStruct_020b0f74_ctx *)c, &out, data, len);
        break;
    case 2:
        gsDebugFormat(3, 0, 8, data_02112ea4);
        if (len > 0x20) {
            len = 0x20;
        }
        out.buffer[0] = 5;
        memcpy(out.buffer + out.len, data, len);
        out.len += len;
        break;
    case 4:
        gsDebugFormat(3, 0, 2, data_02112ec0);
        if (c->fb8 == -1) {
            return;
        }
        for (i = 0; i < 4; i++) {
            if (key[i] != c->key[i]) {
                return;
            }
        }
        if (len < 2) {
            return;
        }
        c->fb8 = -1;
        c->cb(data[0], data + 1, c->arg);
        return;
    case 6:
        gsDebugFormat(3, 0, 8, data_02112ee0);
        for (id = 0; id < 4; id++) {
            if (key[id] != c->key[id]) {
                return;
            }
        }
        if (len < 4) {
            return;
        }
        out.buffer[0] = 7;
        __memcpy(out.buffer + out.len, data, 4);
        out.len += 4;
        __memcpy(&id, data, 4);
        if (!qr_got_recent_message((UnkStruct_020b168c *)c, id)) {
            qr_process_client_message((UnkStruct_020b15c8 *)c, data + 4, len - 4);
        }
        break;
    case 8:
        gsDebugFormat(3, 0, 0x10, data_02112f04);
        return;
    case 3:
    case 5:
    case 7:
        return;
    default:
        return;
    }
    ((s32 (*)(s32, const void *, s32, s32, void *, s32))sendto)(c->sock, out.buffer, out.len, 0, from, 8);
    gsDebugFormat(3, 0, 0x10, data_02112f24, out.len);
    gsDebugBinary(3, 0, 0x20, out.buffer, out.len);
}

void send_keepalive(UnkStruct_020b1c1c *c) {
    qr2_buffer_s buf;
    buf.len = 0;
    qr2_write_packet_header((u8 *)&buf, 8, c->f84);
    sendto(c->sock, buf.buffer, buf.len, 0, (const SOCSockAddrIn *)c->fcc, 8);
    c->fb0 = current_time();
    gsDebugFormat(3, 0, 0x10, data_02112f4c, buf);
}

void send_heartbeat(UnkStruct_020b1c98 *c, s32 arg) {
    qr2_buffer_s buf;
    qr2_buffer_s tmpbuf;
    char num[0x14];
    s32 i;
    u32 t;

    buf.len = 0;
    qr2_write_packet_header((u8 *)&buf, 3, c->f84);
    for (i = 0; i < num_local_ips; i++) {
        OS_SPrintf(num, data_02112f68, i);
        qr2_buffer_addA(&buf, num);
        qr2_buffer_addA(&buf, ((const char * (*)(void *))SOC_InetNtoA)(local_ip_list[i]));
    }
    qr2_buffer_addA(&buf, data_02112f74);
    qr2_buffer_add_int(&buf, c->fc0);
    qr2_buffer_addA(&buf, data_02112f80);
    qr2_buffer_addA(&buf, c->fc8 ? data_02112f88 : data_02112f8c);
    if (arg) {
        qr2_buffer_addA(&buf, data_02112f90);
        qr2_buffer_add_int(&buf, arg);
    }
    qr2_buffer_addA(&buf, data_02112fa0);
    qr2_buffer_addA(&buf, c->f4);
    if (c->fa8) {
        qr2_buffer_addA(&buf, data_02112fac);
        qr2_buffer_add_int(&buf, c->f104);
        qr2_buffer_addA(&buf, data_02112fb8);
        qr2_buffer_add_int(&buf, c->f108);
    }
    if (arg != 2) {
        memcpy(tmpbuf.buffer, buf.buffer, buf.len);
        tmpbuf.len = buf.len;
        qr_build_query_reply(c, tmpbuf.buffer, 0xff, 0, 0xff, 0, 0xff, 0);
        if (0x578 - tmpbuf.len < 1) {
            tmpbuf.len = buf.len;
            qr_build_query_reply(c, tmpbuf.buffer, 0xff, 0, 0, 0, 0, 0);
        }
        memcpy(buf.buffer, tmpbuf.buffer, tmpbuf.len);
        buf.len = tmpbuf.len;
    } else if (0x578 - buf.len >= 1) {
        buf.buffer[buf.len++] = 0;
    }
    sendto(c->sock, buf.buffer, buf.len, 0, (const SOCSockAddrIn *)c->fcc, 8);
    t = current_time();
    c->fac = t;
    c->fb0 = t;
    if (arg) {
        c->fb4 = 0;
    }
    gsDebugFormat(3, 0, 0x10, data_02112fc4, buf.len);
    gsDebugBinary(3, 0, 0x20, buf.buffer, buf.len);
}

#pragma thumb reset

