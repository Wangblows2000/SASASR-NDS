#include <nitro/types.h>
#include "w63/hctx.h"

#pragma thumb on

typedef struct {
    UnkStr20_0208e52c key;
    u8 data[0x20];
} UnkMsg_0208e634;

extern UnkHex_0208e52c data_020fdf08;
extern UnkStr20_0208e52c data_0210ea14;
extern char data_0210ea84[];
extern char sHash_dwc_gamestats2[];
extern char data_0210ea8c[];

void DWCi_Gamestats2SetError(void);
void DWCi_GsFree(void *p);
void memcpy(void *dst, const void *src, u32 n);
void MATH_CalcSHA1(u8 *out, void *data, u32 len);
u32 strlen(const char *s);
void strncpy(char *dst, const char *src, u32 n);
s32 strncmp(const void *a, const void *b, u32 n);
BOOL DWCi_Gamestats2CheckResponse(u8 *buf, s32 len);

void DWCi_Gamestats2CompletedCallback(u8 *buf, s32 len, s32 err) {
    sWork_dwc_gamestats2.unk8 = -1;
    if (sWork_dwc_gamestats2.state == 1) {
        return;
    }
    if (err == 0) {
    switch (sWork_dwc_gamestats2.state) {
    case 5:
        if (len == 0x20) {
            UnkMsg_0208e634 msg;
            u8 *d = (u8 *)sWork_dwc_gamestats2.unk58 + 0x14;
            UnkHex_0208e52c hex = data_020fdf08;
            s32 i;
            {
                u8 *dst = (u8 *)&msg.key;
                const u8 *src = (const u8 *)&data_0210ea14;
                u32 k = 20; do { *dst++ = *src++; } while (--k);
            }
            memcpy(msg.data, buf, 0x20);
            MATH_CalcSHA1(d, &msg, 0x34);
            for (i = 0; i < 20; i++) {
                sWork_dwc_gamestats2.unk58[i * 2] = hex.s[d[i] >> 4];
                sWork_dwc_gamestats2.unk58[i * 2 + 1] = hex.s[d[i] & 0xf];
            }
            *(sWork_dwc_gamestats2.unk58 - strlen(data_0210ea84)) = '&';
            strncpy(sHash_dwc_gamestats2, sWork_dwc_gamestats2.unk58, 0x29);
            sWork_dwc_gamestats2.state = 6;
        } else {
            DWCi_Gamestats2SetError();
        }
        DWCi_GsFree(buf);
        return;
    case 7:
        if (strncmp(buf, data_0210ea8c, strlen(data_0210ea8c)) == 0) {
            DWCi_GsFree(buf);
            DWCi_Gamestats2SetError();
            return;
        }
        if (sWork_dwc_gamestats2.unk60) {
            DWCi_GsFree(sWork_dwc_gamestats2.unk60);
            sWork_dwc_gamestats2.unk60 = 0;
        }
        if (!DWCi_Gamestats2CheckResponse(buf, len)) {
            DWCi_GsFree(buf);
            DWCi_Gamestats2SetError();
            return;
        }
        if (sWork_dwc_gamestats2.unk70 && !sWork_dwc_gamestats2.unk70(buf, len)) {
            DWCi_GsFree(buf);
            DWCi_Gamestats2SetError();
            return;
        }
        sWork_dwc_gamestats2.unk60 = buf;
        sWork_dwc_gamestats2.unk64 = len;
        sWork_dwc_gamestats2.state = 8;
        return;
    }
    } else {
        DWCi_Gamestats2SetError();
    }
}

#pragma thumb reset
