#include <nitro/types.h>
#include <w68/dwc68.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u8 pad2[0x3c];
    u16 count;
    u8 ies[0x80];
} W68Bss;

typedef struct { u8 b[4]; } W68Oui4;
typedef struct { u8 b[5]; } W68Oui5;

extern const W68Oui4 kWcmWpaOui;
extern const W68Oui5 kWcmWmmOui;

W68Ctx *WCMi_GetSystemWork(void);
void MIi_CpuClearFast(int v, void *dst, u32 n);
void MIi_CpuCopyFast(const void *src, void *dst, u32 n);
void MI_CpuCopy(const void *src, void *dst, u8 n);
int MI_CpuCompare(const void *a, const void *b, u32 n);

void WCMi_CopyBssDesc(W68Bss *src, W68Bss *dst) {
    W68Oui4 oui4;
    W68Oui5 oui5;
    W68Ctx *c = WCMi_GetSystemWork();
    u8 total;
    u16 i;
    u8 *p;
    u8 *q;
    MIi_CpuClearFast(0, dst, 0xc0);
    MIi_CpuCopyFast(src, dst, 0x40);
    dst->count = 0;
    if (c->f12df == 1) {
        dst->f0 = 0x20;
    } else {
        dst->f0 = 0x40;
    }
    total = 0;
    p = src->ies;
    q = dst->ies;
    oui4 = kWcmWpaOui;
    oui5 = kWcmWmmOui;
    for (i = 0; i < src->count; i++) {
        u8 id = p[0];
        u8 len = p[1];
        if (id == 0x32 || id == 0x2a || id == 0x2f || id == 7 || id == 0x30) {
            int n = len + 2;
            MI_CpuCopy(p, q, n);
            q += n;
            total += (u8)n;
            dst->count++;
        } else if (id == 0xdd) {
            if (MI_CpuCompare(p + 2, &oui4, 4) == 0 || MI_CpuCompare(p + 2, &oui5, 5) == 0) {
                int n = len + 2;
                MI_CpuCopy(p, q, n);
                q += n;
                total += (u8)n;
                dst->count++;
            }
        }
        p += len + 2;
    }
    if (c->f12df == 1) {
        dst->f0 += (u16)(u32)total;
    } else {
        dst->f0 += total;
    }
}

#pragma thumb reset
