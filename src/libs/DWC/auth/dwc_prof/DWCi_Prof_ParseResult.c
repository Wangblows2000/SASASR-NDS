#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x1d58];
    s8 *results;
    s32 *hits;
    s32 count;
} UnkCtx_02073c1c;

typedef struct {
    const char *k[8];
} UnkKeys_02073c1c;

extern const UnkKeys_02073c1c kResultKeys_dwc_prof;
extern UnkCtx_02073c1c *sProf_dwc_prof;
extern char data_0210c5d0[];
extern char data_0210c5d8[];
extern s32 errno;
extern char data_0210c5e4[];
extern char data_0210c5f0[];

BOOL DWC_Http_ParseResult(UnkCtx_02073c1c *ctx, s32 mode);
char *DWC_Http_GetResultItem(UnkCtx_02073c1c *ctx, const char *key);
s32 DWC_Http_GetBase64ResultItem(UnkCtx_02073c1c *ctx, const char *key, char *buf, u32 n);
void DWCi_SetServerDateTime(void);
s32 atoi(const char *s);
void DWCi_SetError(s32 kind, s32 code);

BOOL DWCi_Prof_ParseResult(void) {
    UnkKeys_02073c1c keys;
    char buf[0x34];
    char num[4];
    BOOL found;
    u32 i;
    UnkCtx_02073c1c *ctx;
    char *s;
    s32 v;
    s32 n;
    s32 j;

    keys = kResultKeys_dwc_prof;
    found = FALSE;
    ctx = sProf_dwc_prof;
    if (!DWC_Http_ParseResult(ctx, 0)) {
        goto fail;
    }
    if (DWC_Http_GetResultItem(ctx, data_0210c5d0)) {
        DWCi_SetServerDateTime();
    }
    s = DWC_Http_GetResultItem(ctx, data_0210c5d8);
    if (s == 0) {
        goto fail;
    }
    v = atoi(s);
    if (errno == 0x22 || v != 200) {
        goto fail;
    }
    if (DWC_Http_GetBase64ResultItem(ctx, data_0210c5e4, num, 4) <= 0) {
        goto fail;
    }
    v = atoi(num);
    if (errno == 0x22) {
        goto fail;
    }
    if (v == 1 || (v >= 100 && v != 100)) {
        DWCi_SetError(0x11, -0x80e8 - v);
        return FALSE;
    }
    for (i = 0; i < 7; i++) {
        if (keys.k[i] != 0) {
            n = DWC_Http_GetBase64ResultItem(ctx, keys.k[i], buf, 0x33);
            if (n < 0) {
                goto fail;
            }
            if (n != 0) {
                found = TRUE;
                if (n < sProf_dwc_prof->count) {
                    goto fail;
                }
                for (j = 0; j < sProf_dwc_prof->count; j++) {
                    if (buf[j] == '1') {
                        sProf_dwc_prof->results[j] |= (s8)(1 << i);
                    }
                }
            }
        }
    }
    n = DWC_Http_GetBase64ResultItem(ctx, data_0210c5f0, buf, 0x33);
    if (n < 0) {
        goto fail;
    }
    if (n == 0) {
        goto fail;
    }
    if (n < sProf_dwc_prof->count) {
        goto fail;
    }
    *sProf_dwc_prof->hits = 0;
    for (j = 0; j < sProf_dwc_prof->count; j++) {
        if (buf[j] == '1') {
            (*sProf_dwc_prof->hits)++;
            if (found) {
                sProf_dwc_prof->results[j] |= ~0x7f;
            } else {
                sProf_dwc_prof->results[j] = 1;
            }
        }
    }
    return TRUE;
fail:
    DWCi_SetError(0x11, -0x80fc);
    return FALSE;
}

#pragma thumb reset
