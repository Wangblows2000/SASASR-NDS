#include <nitro/types.h>
#include "w63/hctx.h"

#pragma thumb on

typedef struct {
    char *path;
    s32 len;
} UnkArg_0208ea6c;

extern char data_0210eb08[];
extern char data_0210ea84[];
extern char data_0210eb10[];
extern char data_0210eb14[];
extern char *sServerUrl_dwc_gamestats2;
extern char data_0210e9f4[];
extern char data_0210eb38[];
extern char data_0210eb64[];
extern char data_0210eb1c[];
extern char sHash_dwc_gamestats2[];

void *DWC_Alloc(u32 heap, u32 size);
void DWC_Free(u32 heap, void *p, u32 a);
s32 DWCi_Gamestats2GetEncodedLength(s32 n);
u32 strlen(const char *s);
s32 OS_SNPrintf(char *dst, u32 n, const char *fmt, ...);
s32 OS_SPrintf(char *dst, const char *fmt, ...);
void memcpy(void *dst, const void *src, u32 n);
s32 DWCi_Gamestats2EncodeData(char *out, u8 *a, s32 alen, u8 *b, u32 blen);

s32 DWCi_Gamestats2StartRequest(char *host, char *path, u8 *data, s32 len, BOOL (*cb)(void *, s32), BOOL flag) {
    char num[16];
    UnkArg_0208ea6c arg;
    s32 n0;
    u32 l1;
    u32 l2;
    s32 l3;
    u32 l4;
    u32 l5;
    u32 l6;
    char *p;

    if (sWork_dwc_gamestats2.unkc != 1) {
        return 3;
    }
    if (sWork_dwc_gamestats2.unk54) {
        DWC_Free(8, sWork_dwc_gamestats2.unk54, 0);
        sWork_dwc_gamestats2.unk54 = 0;
    }
    n0 = DWCi_Gamestats2GetEncodedLength(len + 12);
    l1 = strlen(data_0210eb08);
    l2 = strlen(data_0210ea84);
    l3 = OS_SNPrintf(num, 0x10, data_0210eb10, path);
    l4 = strlen(data_0210eb14);
    l5 = strlen(host);
    l6 = strlen(sServerUrl_dwc_gamestats2);
    sWork_dwc_gamestats2.unk54 = DWC_Alloc(8, n0 + (l1 + ((l2 + (l3 + (l4 + (l5 + (l6 + strlen(data_0210e9f4)))))) + 0x29)));
    if (sWork_dwc_gamestats2.unk54 == 0) {
        return 2;
    }
    OS_SPrintf(sWork_dwc_gamestats2.unk54, data_0210eb1c, sServerUrl_dwc_gamestats2, data_0210e9f4, host, path, data_0210eb38, data_0210eb64);
    p = sWork_dwc_gamestats2.unk54;
    sWork_dwc_gamestats2.unk5c = p + strlen(p);
    sWork_dwc_gamestats2.unk58 = sWork_dwc_gamestats2.unk5c - strlen(data_0210eb08) - 0x28;
    arg.path = path;
    arg.len = len;
    if (DWCi_Gamestats2EncodeData(sWork_dwc_gamestats2.unk5c, (u8 *)&arg, 8, data, len) == 2) {
        DWC_Free(8, sWork_dwc_gamestats2.unk54, 0);
        sWork_dwc_gamestats2.unk54 = 0;
        return 2;
    }
    if (flag) {
        memcpy(sWork_dwc_gamestats2.unk58, sHash_dwc_gamestats2, 0x28);
        sWork_dwc_gamestats2.state = 6;
    } else {
        *(sWork_dwc_gamestats2.unk58 - strlen(data_0210ea84)) = 0;
        sWork_dwc_gamestats2.state = 4;
    }
    sWork_dwc_gamestats2.unk70 = cb;
    return 0;
}

#pragma thumb reset
