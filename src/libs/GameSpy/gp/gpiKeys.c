#include <nitro/types.h>
#include "libs/GameSpy/gp/gpiKeys.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/gp/gpiUtility.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/os/os_printf.h"

typedef struct Info_020a8700 Info_020a8700;

struct Info_020a8700 {
    u8 pad0[0x3b4];
    void *keys;         /* 0x3b4 */
};

#pragma thumb on

void gpiStatusInfoKeyFree(u8 *p0) {
    gsifree(*(u32 *)p0);
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    *(u32 *)p0 = 0;
    gsifree(t0);
    *(u32 *)((u8 *)p0 + 0x4) = 0;
}

s32 gpiStatusInfoKeysInit(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    s32 t1 = (s32)ArrayNew(8, 1, (W33ElemFree)(u32)gpiStatusInfoKeyFree);
    *(u32 *)((u8 *)t0 + 0x3b4) = t1;
    if (t1 == 0) {
        gpiSetErrorString(p0, (s32)data_02110bf4);
        return 1;
    }
    return 0;
}

void gpiStatusInfoKeysDestroy(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)p0 + 0x3b4);
    s32 t1 = *(u32 *)p0;
    if (t0 != 0) {
        ArrayFree((DArrayImplementation *)t0);
        *(u32 *)((u8 *)t1 + 0x3b4) = 0;
    }
}

void gpiStatusInfoKeyCompFunc(u8 *p0, u8 *p1) {
    strcmp((const char *)(*(u32 *)p0), (const char *)(*(u32 *)p1));
}

int gpiStatusInfoAddKey(void *p, void *a1, const char *k, const char *v) {
    GPIKey kv;
    if (k == 0) {
        gpiSetErrorString(p, (s32)data_02110c04);
        return 2;
    }
    if (v == 0) {
        gpiSetErrorString(p, (s32)data_02110c18);
        return 2;
    }
    kv.keyName = (char *)goastrdup((s32)k);
    kv.keyValue = (char *)goastrdup((s32)v);
    ((void (*)(void *, void *, void (*)(void)))ArrayInsertSorted)(a1, &kv, ((void (*)(void))gpiStatusInfoKeyCompFunc));
    return 0;
}

int gpiStatusInfoSetKey(void *p, void *dict, const char *key, const char *val) {
    GPIKey kv;
    GPIKey *e;
    s32 idx;
    if (key == 0) {
        gpiSetErrorString(p, (s32)data_02110c04);
        return 2;
    }
    kv.keyName = (char *)goastrdup((s32)key);
    idx = ((s32 (*)(void *, GPIKey *, void (*)(void), int, int))ArraySearch)(dict, &kv, ((void (*)(void))gpiStatusInfoKeyCompFunc), 0, 1);
    if (idx != -1) {
        e = ArrayNth(dict, idx);
        gsifree((s32)e->keyValue);
        e->keyValue = (char *)goastrdup((s32)val);
    }
    gsifree((s32)kv.keyName);
    kv.keyName = 0;
    return 0;
}

int gpiStatusInfoCheckKey(void *p, void *dict, const char *key, char **out) {
    GPIKey kv;
    GPIKey *e;
    s32 idx;
    if (key == 0) {
        gpiSetErrorString(p, (s32)data_02110c04);
        return 2;
    }
    kv.keyName = (char *)goastrdup((s32)key);
    idx = ((s32 (*)(void *, GPIKey *, void (*)(void), int, int))ArraySearch)(dict, &kv, ((void (*)(void))gpiStatusInfoKeyCompFunc), 0, 1);
    if (idx != -1) {
        e = ArrayNth(dict, idx);
        *out = e->keyValue;
    }
    gsifree((s32)kv.keyName);
    kv.keyName = 0;
    return 0;
}

#pragma thumb reset

/* growable text buffer used by the presence connection (0x020a3xxx-0x020a8xxx) */

#pragma thumb on

static inline u32 B64Len_020a8700(const char *s) {
    return (strlen(s) % 3) ? ((4 - strlen(s) % 3) + (strlen(s) * 4) / 3) : ((strlen(s) * 4) / 3);
}

s32 gpiSaveKeysToBuffer(W97Conn_gpiSaveKeysToBuffer **conn, char **out) {
    char hdr[0x40];
    Info_020a8700 *o = *(Info_020a8700 **)conn;
    s32 total = 0;
    s32 n;
    GPIKey *kv;
    char *s;
    s32 i;
    char *p;

    n = ArrayLength(o->keys);
    OS_SPrintf(hdr, data_02110c2c, n);
    for (i = 0; i < n; i++) {
        kv = ArrayNth(o->keys, i);
        { u32 kl = B64Len_020a8700(kv->keyName); total += kl + 2 + B64Len_020a8700(kv->keyValue); }
    }
    *out = ((void * (*)(u32))gsimalloc)(strlen(hdr) + total + 1);
    if (*out == NULL) {
        gsDebugFormat(1, 2, 1, data_02110c38);
        gpiSetErrorString((u8 *)conn, (s32)data_02110bf4);
        return 1;
    }
    p = *out + OS_SPrintf(*out, hdr);
    for (i = 0; i < n; i++) {
        kv = ArrayNth(o->keys, i);
        strcat(p, data_02110c64);
        p++;
        s = kv->keyName;
        B64Encode(s, p, strlen(s), 2);
        p += B64Len_020a8700(kv->keyName);
        strcat(p, data_02110c64);
        p++;
        s = kv->keyValue;
        B64Encode(s, p, strlen(s), 2);
        p += B64Len_020a8700(kv->keyValue);
    }
    return 0;
}

#pragma thumb reset

