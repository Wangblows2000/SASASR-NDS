#include <nitro/types.h>

#pragma thumb on

extern char data_0210c298[];
extern char data_0210c2a4[];
extern char data_0210c2ac[];
extern char data_0210c2b4[];
extern char data_0210c2bc[];
extern char data_0210c2c4[];
extern char data_0210c2cc[];
extern char data_0210c2d4[];
extern char data_0210c2dc[];
extern char data_0210c2e4[];
extern char data_0210c2ec[];
extern char data_0210c2f4[];
extern char data_0210c2fc[];
extern char data_0210c304[];
extern char data_0210c30c[];
extern char data_0210c314[];
extern char data_0210c32c[];
extern char data_0210c338[];

s32 OS_SNPrintf(char *dst, u32 n, const char *fmt, ...);
u32 strlen(const char *s);
u32 wcslen(const u16 *s);
s32 DWC_Http_Add_PostBase64Item(void *ctx, const char *key, const void *val, u32 len);
s32 DWC_Http_Add_HeaderItem(void *ctx, const char *key, const char *val);

BOOL DWCi_Auth_AddConsoleItems(void *ctx, char *in, s32 mode) {
    char buf[0x21];

    OS_SNPrintf(buf, 0x21, data_0210c298, 5, 3);
    if (DWC_Http_Add_PostBase64Item(ctx, data_0210c2a4, buf, strlen(buf))) {
        return FALSE;
    }
    if (DWC_Http_Add_PostBase64Item(ctx, data_0210c2ac, in, strlen(in))) {
        return FALSE;
    }
    if (DWC_Http_Add_PostBase64Item(ctx, data_0210c2b4, in + 0xe, strlen(in + 0xe))) {
        return FALSE;
    }
    if (DWC_Http_Add_PostBase64Item(ctx, data_0210c2bc, in + 0x41, strlen(in + 0x41))) {
        return FALSE;
    }
    if (DWC_Http_Add_PostBase64Item(ctx, data_0210c2c4, in + 0x6f, strlen(in + 0x6f))) {
        return FALSE;
    }
    if (DWC_Http_Add_PostBase64Item(ctx, data_0210c2cc, in + 0x15, strlen(in + 0x15))) {
        return FALSE;
    }
    if (DWC_Http_Add_PostBase64Item(ctx, data_0210c2d4, in + 0x1a, strlen(in + 0x1a))) {
        return FALSE;
    }
    if (DWC_Http_Add_PostBase64Item(ctx, data_0210c2dc, in + 0x1d, strlen(in + 0x1d))) {
        return FALSE;
    }
    if (DWC_Http_Add_PostBase64Item(ctx, data_0210c2e4, in + 0x1f, strlen(in + 0x1f))) {
        return FALSE;
    }
    if (DWC_Http_Add_PostBase64Item(ctx, data_0210c2ec, in + 0x2c, strlen(in + 0x2c))) {
        return FALSE;
    }
    if (DWC_Http_Add_PostBase64Item(ctx, data_0210c2f4, in + 0x2f, strlen(in + 0x2f))) {
        return FALSE;
    }
    if (DWC_Http_Add_PostBase64Item(ctx, data_0210c2fc, in + 0x34, strlen(in + 0x34))) {
        return FALSE;
    }
    if (DWC_Http_Add_PostBase64Item(ctx, data_0210c304, in + 0x7e, wcslen((u16 *)(in + 0x7e)) * 2)) {
        return FALSE;
    }
    if (mode == 1) {
        if (DWC_Http_Add_PostBase64Item(ctx, data_0210c30c, in + 0x4e, strlen(in + 0x4e))) {
            return FALSE;
        }
    }
    OS_SNPrintf(buf, 0x21, data_0210c314, 5, 3);
    if (DWC_Http_Add_HeaderItem(ctx, data_0210c32c, buf)) {
        return FALSE;
    }
    if (DWC_Http_Add_HeaderItem(ctx, data_0210c338, in + 0x15)) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
