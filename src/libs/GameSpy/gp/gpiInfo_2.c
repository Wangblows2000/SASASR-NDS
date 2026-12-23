#include <nitro/types.h>
#include "libs/GameSpy/gp/gpiInfo.h"
#include "engine/Audio/AudioUtil.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/gp/gpi.h"
#include "libs/GameSpy/gp/gpiBuffer.h"
#include "libs/GameSpy/gp/gpiCallback.h"
#include "libs/GameSpy/gp/gpiOperation.h"
#include "libs/GameSpy/gp/gpiProfile.h"
#include "libs/GameSpy/gp/gpiUtility.h"
#include "libs/GameSpy/gt2/gt2Message.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/strtoul.h"
#include "libs/NitroSDK/os/os_printf.h"

#pragma thumb on

int gpiAddLocalInfo(u8 **p, void *buf) {
    u8 *o = *p;
    if (*(s32 *)(o + 0x5e8) > 0) {
        gpiAppendStringToBuffer((s32)p, (s32)buf, (s32)data_02110a68);
        gpiAppendIntToBuffer(p, buf, *(u32 *)(o + 0x198));
        gpiAppendStringToBuffer((s32)p, (s32)buf, (s32)*(char **)(o + 0x5e0));
        gpiAppendStringToBuffer((s32)p, (s32)buf, (s32)data_02110a80);
        gpiAppendIntToBuffer(p, buf, *(u32 *)(o + 0x1a4));
        gpiAppendStringToBuffer((s32)p, (s32)buf, (s32)data_02110a8c);
        *(s32 *)(o + 0x5e8) = 0;
    }
    if (*(s32 *)(o + 0x5f8) > 0) {
        gpiAppendStringToBuffer((s32)p, (s32)buf, (s32)data_02110a94);
        gpiAppendIntToBuffer(p, buf, *(u32 *)(o + 0x198));
        gpiAppendStringToBuffer((s32)p, (s32)buf, (s32)*(char **)(o + 0x5f0));
        gpiAppendStringToBuffer((s32)p, (s32)buf, (s32)data_02110a8c);
        *(s32 *)(o + 0x5f8) = 0;
    }
    return 0;
}

s32 gpiSendLocalInfo(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)p0;
    s32 t1 = ((s32 (*)())gpiAppendStringToBuffer)(p0, (*(u32 *)p0 + 0x5e0), p1, p1);
    s32 v2 = t1;
    if (t1 == 0) {
        s32 t3 = ((s32 (*)())gpiAppendStringToBuffer)(p0, (t0 + 0x5e0), p2);
        s32 v4 = t3;
        if (t3 == 0) {
            v4 = 0;
        }
        v2 = v4;
    }
    return v2;
}

s32 gpiSendUserInfo(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)p0;
    s32 t1 = ((s32 (*)())gpiAppendStringToBuffer)(p0, (*(u32 *)p0 + 0x5f0), p1, p1);
    s32 v2 = t1;
    if (t1 == 0) {
        s32 t3 = ((s32 (*)())gpiAppendStringToBuffer)(p0, (t0 + 0x5f0), p2);
        s32 v4 = t3;
        if (t3 == 0) {
            v4 = 0;
        }
        v2 = v4;
    }
    return v2;
}

#pragma thumb reset

/* growable text buffer used by the presence connection (0x020a3xxx-0x020a8xxx) */

#pragma thumb on

s32 gpiSetInfoi(W97Conn_gpiSetInfoi **conn, s32 key, s32 val) {
    char buf[0x10];
    s32 r;

    switch (key) {
    case 0x708:
        if (val < 0) {
            gpiSetErrorString((u8 *)conn, (s32)data_02110aa8);
            return 2;
        }
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_021109b0, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x70b:
        switch (val) {
        case 0x500:
            r = gpiSendLocalInfo((u8 *)conn, (s32)data_021109f0, (s32)data_02110ac0);
            if (r != 0)
                return r;
            break;
        case 0x501:
            r = gpiSendLocalInfo((u8 *)conn, (s32)data_021109f0, (s32)data_02110ac4);
            if (r != 0)
                return r;
            break;
        case 0x502:
            r = gpiSendLocalInfo((u8 *)conn, (s32)data_021109f0, (s32)data_02110ac8);
            if (r != 0)
                return r;
            break;
        default:
            gpiSetErrorString((u8 *)conn, (s32)data_02110acc);
            return 2;
        }
        break;
    case 0x706:
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_02110998, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x70c:
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendUserInfo((u8 *)conn, (s32)data_02110adc, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x70d:
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendUserInfo((u8 *)conn, (s32)data_02110aec, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x70e:
        OS_SPrintf(buf, data_02110abc, val / 16);
        r = gpiSendUserInfo((u8 *)conn, (s32)data_02110af8, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x710:
        OS_SPrintf(buf, data_02110abc, val / 4);
        r = gpiSendUserInfo((u8 *)conn, (s32)data_02110b04, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x712:
        OS_SPrintf(buf, data_02110abc, val / 4);
        r = gpiSendUserInfo((u8 *)conn, (s32)data_02110b14, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x713:
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendUserInfo((u8 *)conn, (s32)data_02110b24, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x714:
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendUserInfo((u8 *)conn, (s32)data_02110b34, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x715:
        if (val != 0)
            val = 1;
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendUserInfo((u8 *)conn, (s32)data_02110b48, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x718:
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_02110a08, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x719:
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_02110a10, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x71a:
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_02110a18, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x71b:
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_02110a20, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x71c:
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_02110a28, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x71d:
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_02110a30, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x71e:
        OS_SPrintf(buf, data_02110abc, val);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_02110a38, (s32)buf);
        if (r != 0)
            return r;
        break;
    default:
        gpiSetErrorString((u8 *)conn, (s32)data_02110b58);
        return 2;
    }
    return 0;
}

#pragma thumb reset

/* growable text buffer used by the presence connection (0x020a3xxx-0x020a8xxx) */

#pragma thumb on

s32 gpiSetInfos(W97Conn_gpiSetInfos **conn, s32 info, const char *value) {
    char buf[0x101];
    char tmp[0x2d];
    char *c = (char *)*conn;
    int sex;
    s32 r;

    if (value == NULL) {
        gpiSetErrorString((u8 *)conn, (s32)data_02110b68);
        return 2;
    }

    switch (info) {
    case 0x700:
        if (value[0] == '\0') {
            gpiSetErrorString((u8 *)conn, (s32)data_02110b68);
            return 2;
        }
        strzcpy((s32)buf, (s32)value, 0x1f);
        strzcpy((s32)(c + 0x110), (s32)buf, 0x1f);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_02110960, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x701:
        if (value[0] == '\0') {
            gpiSetErrorString((u8 *)conn, (s32)data_02110b68);
            return 2;
        }
        strzcpy((s32)buf, (s32)value, 0x15);
        strzcpy((s32)(c + 0x12f), (s32)buf, 0x15);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_02110968, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x702:
        if (value[0] == '\0') {
            gpiSetErrorString((u8 *)conn, (s32)data_02110b68);
            return 2;
        }
        strzcpy((s32)buf, (s32)value, 0x33);
        _strlwr(buf);
        strzcpy((s32)(c + 0x144), (s32)buf, 0x33);
        r = gpiSendUserInfo((u8 *)conn, (s32)data_02110978, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x703:
        if (value[0] == '\0') {
            gpiSetErrorString((u8 *)conn, (s32)data_02110b68);
            return 2;
        }
        strzcpy((s32)buf, (s32)value, 0x1f);
        strzcpy((s32)(c + 0x177), (s32)buf, 0x1f);
        gpiEncodeString(c + 0x177, tmp);
        r = gpiSendUserInfo((u8 *)conn, (s32)data_02110b78, (s32)tmp);
        if (r != 0)
            return r;
        break;
    case 0x704:
        strzcpy((s32)buf, (s32)value, 0x1f);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_02110980, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x705:
        strzcpy((s32)buf, (s32)value, 0x1f);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_0211098c, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x707:
        strzcpy((s32)buf, (s32)value, 0x4c);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_021109a4, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x708:
        strzcpy((s32)buf, (s32)value, 0xb);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_021109b0, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x709:
        if (strlen(value) != 2) {
            gpiSetErrorString((u8 *)conn, (s32)data_02110b88);
            return 2;
        }
        strzcpy((s32)buf, (s32)value, 3);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_021109bc, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x70b:
        sex = value[0];
        if (sex >= 0 && sex < 0x80)
            sex = __upper_mapC[sex];
        if ((char)sex == 'M') {
            u8 *w = (u8 *)buf;
            const u8 *q = (const u8 *)data_02110ac0;
            w[0] = q[0];
            w[1] = q[1];
        } else if ((char)sex == 'F') {
            u8 *w = (u8 *)buf;
            const u8 *q = (const u8 *)data_02110ac4;
            w[0] = q[0];
            w[1] = q[1];
        } else {
            u8 *w = (u8 *)buf;
            const u8 *q = (const u8 *)data_02110ac8;
            w[0] = q[0];
            w[1] = q[1];
        }
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_021109f0, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x706:
        strzcpy((s32)buf, (s32)value, 0x100);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_02110998, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x70d:
        r = gpiSetInfoi((W97Conn_gpiSetInfoi **)conn, 0x70d, ((s32 (*)(const char *))atoi)(value));
        if (r != 0)
            return r;
        break;
    case 0x70e:
        r = gpiSetInfoi((W97Conn_gpiSetInfoi **)conn, 0x70e, ((s32 (*)(const char *))atoi)(value));
        if (r != 0)
            return r;
        break;
    case 0x70f:
        strzcpy((s32)buf, (s32)value, 0x100);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_02110ba0, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x710:
        r = gpiSetInfoi((W97Conn_gpiSetInfoi **)conn, 0x710, ((s32 (*)(const char *))atoi)(value));
        if (r != 0)
            return r;
        break;
    case 0x711:
        strzcpy((s32)buf, (s32)value, 0x100);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_02110bb4, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x712:
        r = gpiSetInfoi((W97Conn_gpiSetInfoi **)conn, 0x712, ((s32 (*)(const char *))atoi)(value));
        if (r != 0)
            return r;
        break;
    case 0x714:
        r = gpiSetInfoi((W97Conn_gpiSetInfoi **)conn, 0x714, ((s32 (*)(const char *))atoi)(value));
        if (r != 0)
            return r;
        break;
    case 0x715:
        r = gpiSetInfoi((W97Conn_gpiSetInfoi **)conn, 0x715, ((s32 (*)(const char *))atoi)(value));
        if (r != 0)
            return r;
        break;
    case 0x716:
        strzcpy((s32)buf, (s32)value, 0x100);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_02110bc8, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x717:
        strzcpy((s32)buf, (s32)value, 0x33);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_02110a00, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x718:
        strzcpy((s32)buf, (s32)value, 0x100);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_02110a08, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x719:
        strzcpy((s32)buf, (s32)value, 0x100);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_02110a10, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x71a:
        strzcpy((s32)buf, (s32)value, 0x100);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_02110a18, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x71b:
        strzcpy((s32)buf, (s32)value, 0x100);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_02110a20, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x71c:
        strzcpy((s32)buf, (s32)value, 0x100);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_02110a28, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x71d:
        strzcpy((s32)buf, (s32)value, 0x100);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_02110a30, (s32)buf);
        if (r != 0)
            return r;
        break;
    case 0x71e:
        strzcpy((s32)buf, (s32)value, 0x100);
        r = gpiSendLocalInfo((u8 *)conn, (s32)data_02110a38, (s32)buf);
        if (r != 0)
            return r;
        break;
    default:
        gpiSetErrorString((u8 *)conn, (s32)data_02110b58);
        return 2;
    }
    return 0;
}

int gpiSendGetInfo(u8 **p, u32 a1, u32 a2) {
    u8 *o = *p;
    gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)data_02110bd4);
    gpiAppendIntToBuffer(p, o + 0x210, *(u32 *)(o + 0x198));
    gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)data_02110954);
    gpiAppendIntToBuffer(p, o + 0x210, a1);
    gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)data_02110bec);
    gpiAppendIntToBuffer(p, o + 0x210, a2);
    gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)data_02110a8c);
    return 0;
}

int gpiGetInfo(u8 **p, u32 id, s32 mode, BOOL block, u32 cb, u32 arg) {
    GPIProfile *it;
    GPIOperation *node;
    GPICallback pair;
    GTI2Socket *req;
    u8 *o;
    BOOL use;
    s32 x;
    int r;
    o = *p;
    node = 0;
    use = FALSE;
    if (mode == 1)
        use = TRUE;
    if (*(s32 *)(o + 0x100) == 0)
        use = FALSE;
    if (cb != 0 && use && gpiGetProfile((W36Obj *)p, id, (void **)&it) && it->cache != 0) {
        req = ((void * (*)(u32))gsimalloc)(0x204);
        if (req == 0) {
            gpiSetErrorString((u8 *)p, (s32)data_02110a58);
            return 1;
        }
        gpiInfoCacheToArg((Src_020a7264 *)it->cache, (Dst_020a7264 *)req);
        req->socket = 0;
        req->ip = id;
        pair.callback = cb;
        pair.param = (void *)arg;
        r = gpiAddOperation(p, 2, 0, &node, 1, cb, arg);
        if (r != 0)
            return r;
        x = node->id;
        r = gpiAddCallback(p, pair, req, (u8 *)node, 0);
        if (r != 0)
            return r;
        gpiRemoveOperation(p, node);
    } else {
        r = gpiAddOperation(p, 2, 0, &node, block, cb, arg);
        if (r != 0)
            return r;
        x = node->id;
        r = gpiSendGetInfo(p, id, x);
        if (r != 0)
            return r;
    }
    if (block) {
        r = gpiProcess(p, x);
        if (r != 0)
            return r;
    }
    return 0;
}

BOOL gpiSetInfoCache(u8 **p, GPIProfile *x, GPIInfoCache *d) {
    u8 *o = *p;
    GPIInfoCache *n;
    if (*(u32 *)(o + 0x100) == 0)
        return TRUE;
    gpiFreeInfoCache(x);
    n = ((void * (*)(u32))gsimalloc)(sizeof(GPIInfoCache));
    x->cache = n;
    if (n != 0) {
        *n = *d;
        x->cache->nick = (char *)goastrdup((s32)d->nick);
        x->cache->uniquenick = (char *)goastrdup((s32)d->uniquenick);
        x->cache->email = (char *)goastrdup((s32)d->email);
        x->cache->firstname = (char *)goastrdup((s32)d->firstname);
        x->cache->lastname = (char *)goastrdup((s32)d->lastname);
        x->cache->homepage = (char *)goastrdup((s32)d->homepage);
        x->cache->aimname = (char *)goastrdup((s32)d->aimname);
    }
    if (x->cache != 0)
        return TRUE;
    return FALSE;
}

void gpiFreeInfoCache(GPIProfile *x) {
    if (x->cache != 0) {
        gsifree((s32)x->cache->nick);
        x->cache->nick = 0;
        gsifree((s32)x->cache->uniquenick);
        x->cache->uniquenick = 0;
        gsifree((s32)x->cache->email);
        x->cache->email = 0;
        gsifree((s32)x->cache->firstname);
        x->cache->firstname = 0;
        gsifree((s32)x->cache->lastname);
        x->cache->lastname = 0;
        gsifree((s32)x->cache->homepage);
        x->cache->homepage = 0;
        gsifree((s32)x->cache->aimname);
        x->cache->aimname = 0;
        gsifree((s32)x->cache);
        x->cache = 0;
    }
}

#pragma thumb reset

