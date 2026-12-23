#include <nitro/types.h>
#include "base.h"

typedef struct UnkMod_02071758 UnkMod_02071758;

struct UnkMod_02071758 {
    u32 f0;
    u8 *ctx;
    s32 f8;
};

extern UnkMod_02071758 sAuth_dwc_auth;
extern s32 errno;
extern char data_0210c100[];
extern char data_0210c108[];
extern char data_0210c114[];
extern char data_0210c120[];
extern char data_0210c128[];
extern char data_0210c130[];
extern char data_0210c13c[];
extern char data_0210c148[];

#define CTX (sAuth_dwc_auth.ctx)
#define CU32(o) (*(u32 *)(CTX + (o)))
#define CS32(o) (*(s32 *)(CTX + (o)))

char *DWC_Http_GetResultItem(u32 h, const char *key);
void DWCi_SetServerDateTime(void *p);
s32 atoi(const char *s);
s32 DWC_Http_GetBase64ResultItem(u32 h, const char *key, char *buf, u32 len);
s32 DWC_Http_CopyResultItem(u32 h, const char *key, char *buf, u32 len);
s32 strtol(const char *s, char **end, s32 base);
u32 strlen(const char *s);

#pragma thumb on
s32 DWCi_Auth_ReadResultItems(void) {
    char *p = NULL;
    s32 n;
    p = DWC_Http_GetResultItem(CU32(0x1314), data_0210c100);
    if (p != NULL) {
        DWCi_SetServerDateTime(p);
    }
    p = NULL;
    errno = 0;
    n = atoi(DWC_Http_GetResultItem(CU32(0x1314), data_0210c108));
    if (errno == 0x22) {
        CS32(0x1008) = 0x4e85;
        return 0xc;
    }
    if (n != 200) {
        CS32(0x1008) = n + 0x59d8;
        return 0x12;
    }
    if (DWC_Http_GetBase64ResultItem(CU32(0x1314), data_0210c114, (char *)CTX + 0x100c, 4) <= 0) {
        CS32(0x1008) = 0x4e85;
        return 0xe;
    }
    n = strtol((char *)CTX + 0x100c, &p, 10);
    if (p != (char *)CTX + 0x100c + strlen((char *)CTX + 0x100c)) {
        CS32(0x1008) = 0x4e85;
        return 0xc;
    }
    CS32(0x1008) = n + 0x4e20;
    if (n < 100) {
        CTX[0x1052] = 0;
        CTX[0x101f] = 0;
        CTX[0x117f] = 0;
        CTX[0x1010] = 0;
        CTX[0x1188] = 0;
        DWC_Http_GetBase64ResultItem(CU32(0x1314), data_0210c120, (char *)CTX + 0x1052, 0x12d);
        DWC_Http_GetBase64ResultItem(CU32(0x1314), data_0210c128, (char *)CTX + 0x101f, 0x33);
        DWC_Http_GetBase64ResultItem(CU32(0x1314), data_0210c130, (char *)CTX + 0x117f, 9);
        DWC_Http_GetBase64ResultItem(CU32(0x1314), data_0210c13c, (char *)CTX + 0x1010, 0xf);
        DWC_Http_CopyResultItem(CU32(0x1314), data_0210c148, (char *)CTX + 0x1188, 0x41);
        CTX[0x11b3] = 0;
        if (n != 40) {
            sAuth_dwc_auth.f8 = 1;
        } else {
            sAuth_dwc_auth.f8 = 2;
        }
    }
    return 0;
}
#pragma thumb reset
