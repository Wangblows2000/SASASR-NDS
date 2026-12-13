#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *entries;
    u32 max;
    u32 count;
} UnkTbl_02072b2c;

typedef struct {
    u8 pad0[0x1a44];
    char *buf;
    u8 pad1a48[0x2c];
    u8 entries[0x100];
} UnkCtx_02072b2c;

extern char data_0210c38c[];
extern char data_0210c46c[];
extern char data_0210c470[];
extern char data_0210c47c[];
extern char data_0210c3bc[];
extern char data_0210c480[];
extern char data_0210c484[];
extern char data_0210c488[];

void func_020d5174(void *dst, s32 v, u32 n);
char *func_020e3a28(const char *s, const char *sub);
u32 func_020e378c(const char *s);
s32 func_020e392c(const char *a, const char *b, u32 n);
s32 func_02072a68(UnkCtx_02072b2c *ctx, UnkTbl_02072b2c *tbl, const char *key, const char *val);

BOOL func_02072b2c(UnkCtx_02072b2c *ctx, s32 mode) {
    UnkTbl_02072b2c tbl;
    char c1;
    char c2;
    char *hdrEnd;
    char *bodyEnd;
    char c3;
    char *code;
    char cs;
    char *sp;
    char *start;
    char *line;
    char *sep;
    char *val;
    char *eol;

    tbl.entries = ctx->entries;
    tbl.max = 0x20;
    tbl.count = 0;
    func_020d5174(ctx->entries, 0, 0x100);
    start = ctx->buf;
    hdrEnd = func_020e3a28(start, data_0210c38c);
    if (hdrEnd == 0) {
        return FALSE;
    }
    bodyEnd = hdrEnd + 4 + func_020e378c(hdrEnd + 4);
    sp = func_020e3a28(start, data_0210c46c);
    if (sp == 0) {
        return FALSE;
    }
    code = sp + 1;
    cs = code[3];
    code[3] = 0;
    if (func_02072a68(ctx, &tbl, data_0210c470, code) != 1) {
        code[3] = cs;
        return FALSE;
    }
    code[3] = cs;
    if (mode == 1 || func_020e392c(code, data_0210c47c, 3) != 0) {
        return TRUE;
    }
    line = func_020e3a28(code + 4, data_0210c3bc);
    if (line == 0) {
        return FALSE;
    }
    line += 2;
    while (line[0] != '\r' && line[1] != '\n') {
        sep = func_020e3a28(line, data_0210c480);
        if (sep == 0) {
            break;
        }
        c1 = *sep;
        *sep = 0;
        val = sep + 2;
        eol = func_020e3a28(val, data_0210c3bc);
        if (eol == 0) {
            *sep = c1;
            break;
        }
        c2 = *eol;
        *eol = 0;
        if (func_02072a68(ctx, &tbl, line, val) != 1) {
            *sep = c1;
            *eol = c2;
            return FALSE;
        }
        line = val + func_020e378c(val) + 2;
        *sep = c1;
        *eol = c2;
    }
    line = hdrEnd + 4;
    while (line < bodyEnd) {
        sep = func_020e3a28(line, data_0210c484);
        if (sep == 0) {
            break;
        }
        c3 = *sep;
        *sep = 0;
        val = sep + 1;
        eol = func_020e3a28(val, data_0210c488);
        if (eol == 0) {
            eol = func_020e3a28(val, data_0210c3bc);
        }
        if (eol != 0) {
            c2 = *eol;
            *eol = 0;
        }
        if (func_02072a68(ctx, &tbl, line, val) != 1) {
            *sep = c3;
            if (eol != 0) {
                *eol = c2;
            }
            return FALSE;
        }
        line = val + func_020e378c(val) + 1;
        *sep = c3;
        if (eol != 0) {
            *eol = c2;
        }
    }
    return TRUE;
}

#pragma thumb reset
