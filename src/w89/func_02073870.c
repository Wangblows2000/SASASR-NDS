#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x1be0];
    s32 f1be0;
    u8 pad1be4[0x6c];
    s32 f1c50;
    char url[0x101];
    u8 pad1d55[3];
    void *results;
    u32 f1d5c;
    s32 count;
} UnkCtx_02073870;

typedef struct {
    char *url;
    u32 f4;
    u32 f8;
    void *cb0;
    void *cb1;
    u32 f14;
    s32 timeout;
} UnkCfg_02073870;

typedef struct {
    u8 pad0[4];
    void *f4;
} UnkStruct_02129724;

extern UnkCtx_02073870 *data_0211dcf0;
extern char *data_0210c0c4;
extern char data_0210c590[];
extern char data_0210c598[];
extern s32 data_0211dc70;
extern char data_0210c59c[];
extern char data_0210c5a4[];
extern char data_0210c5ac[];
extern char data_0210c5b8[];
extern char data_0210c5c0[];
extern char data_0210c5c8[];
extern UnkStruct_02129724 data_02129724;

u32 func_020e4a04(const u16 *s);
u16 *func_020e4a18(u16 *dst, const u16 *src);
void func_020d5174(void *dst, s32 v, u32 n);
void func_020d5208(const void *src, void *dst, u32 n);
void *func_020758c0(u32 heap, u32 size);
void func_020758ec(u32 heap, void *p, u32 a);
char *func_020e3818(char *dst, const char *src, u32 n);
char *func_020e3a28(const char *s, const char *sub);
void func_02073dc8(void);
void func_02073dd4(void);
s32 func_02072094(UnkCtx_02073870 *ctx, UnkCfg_02073870 *cfg);
BOOL func_02071c54(void *info);
BOOL func_02071e30(UnkCtx_02073870 *ctx, void *info, s32 mode);
s32 func_020727a4(UnkCtx_02073870 *ctx, const char *key, const void *val, u32 len);
s32 func_02072858(UnkCtx_02073870 *ctx, const char *s);
s32 func_0207215c(UnkCtx_02073870 *ctx);
s32 func_020d6ec4(void *p);
void func_020721c8(UnkCtx_02073870 *ctx, s32 n);
void func_02072610(UnkCtx_02073870 *ctx);

BOOL func_02073870(u16 **strs, s32 count, char *type, s32 timeout, void *results, u32 a5, char *region) {
    u8 info[0x94];
    UnkCfg_02073870 cfg;
    s32 total;
    u16 *buf = 0;
    char *p;
    s32 i;
    s32 pos;
    s32 end;

    if (strs == 0 || count <= 0 || count > 50 || results == 0 || a5 == 0) {
        return FALSE;
    }
    total = 0;
    for (i = 0; i < count; i++) {
        total += func_020e4a04(strs[i]) + 1;
    }
    if (total - 1 <= 0 || total - 1 > 500) {
        return FALSE;
    }
    if (data_0211dcf0 != 0) {
        return FALSE;
    }
    func_020d5174(results, 0, count);
    data_0211dcf0 = func_020758c0(0, sizeof(UnkCtx_02073870));
    if (data_0211dcf0 == 0) {
        goto fail;
    }
    func_020d5174(data_0211dcf0, 0, sizeof(UnkCtx_02073870));
    data_0211dcf0->f1c50 = 0;
    func_020d5174(info, 0, sizeof(info));
    data_0211dcf0->results = results;
    data_0211dcf0->f1d5c = a5;
    data_0211dcf0->count = count;
    func_020e3818(data_0211dcf0->url, data_0210c0c4, 0x100);
    data_0211dcf0->url[0x100] = 0;
    p = func_020e3a28(data_0211dcf0->url, data_0210c590);
    if (p == 0) {
        goto fail;
    }
    func_020d5208(data_0210c598, p, 4);
    cfg.url = data_0211dcf0->url;
    cfg.f4 = 0;
    cfg.f8 = 0x400;
    cfg.cb0 = func_02073dc8;
    cfg.cb1 = func_02073dd4;
    cfg.f14 = 0;
    if (timeout <= 0) {
        cfg.timeout = 10000;
    } else {
        cfg.timeout = timeout;
    }
    if (func_02072094(data_0211dcf0, &cfg) != 0) {
        goto fail;
    }
    data_0211dcf0->f1c50 = 1;
    if (!func_02071c54(info)) {
        goto fail;
    }
    if (!func_02071e30(data_0211dcf0, info, data_0211dc70)) {
        goto fail;
    }
    if (func_020727a4(data_0211dcf0, data_0210c59c, region, 1)) {
        goto fail;
    }
    if (func_020727a4(data_0211dcf0, data_0210c5a4, data_0210c5ac, 8)) {
        goto fail;
    }
    if (type != 0 && func_020727a4(data_0211dcf0, data_0210c5b8, type, 4)) {
        goto fail;
    }
    if (func_02072858(data_0211dcf0, data_0210c5c0)) {
        goto fail;
    }
    buf = func_020758c0(0, total * 2);
    if (buf == 0) {
        goto fail;
    }
    pos = 0;
    for (i = 0; i < count; i++) {
        func_020e4a18(buf + pos, strs[i]);
        end = pos + func_020e4a04(strs[i]);
        if (end >= total - 1) {
            break;
        }
        buf[end] = 9;
        pos = end + 1;
    }
    if (func_020727a4(data_0211dcf0, data_0210c5c8, buf, (total - 1) * 2)) {
        goto fail;
    }
    func_020758ec(0, buf, 0);
    buf = 0;
    if (func_0207215c(data_0211dcf0)) {
        goto fail;
    }
    func_020721c8(data_0211dcf0, func_020d6ec4(data_02129724.f4) - 1);
    if (data_0211dcf0->f1be0 != 0) {
        return TRUE;
    }
fail:
    if (buf != 0) {
        func_020758ec(0, buf, 0);
    }
    if (data_0211dcf0 != 0) {
        if (data_0211dcf0->f1c50 == 1) {
            func_02072610(data_0211dcf0);
        }
        func_020758ec(0, data_0211dcf0, 0);
        data_0211dcf0 = 0;
    }
    return FALSE;
}

#pragma thumb reset
