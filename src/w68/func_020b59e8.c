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

extern const W68Oui4 data_020fe114;
extern const W68Oui5 data_020fe118;

W68Ctx *func_020b5490(void);
void func_020d50b8(int v, void *dst, u32 n);
void func_020d5104(const void *src, void *dst, u32 n);
void func_020d5368(const void *src, void *dst, u8 n);
int func_020d5338(const void *a, const void *b, u32 n);

void func_020b59e8(W68Bss *src, W68Bss *dst) {
    W68Oui4 oui4;
    W68Oui5 oui5;
    W68Ctx *c = func_020b5490();
    u8 total;
    u16 i;
    u8 *p;
    u8 *q;
    func_020d50b8(0, dst, 0xc0);
    func_020d5104(src, dst, 0x40);
    dst->count = 0;
    if (c->f12df == 1) {
        dst->f0 = 0x20;
    } else {
        dst->f0 = 0x40;
    }
    total = 0;
    p = src->ies;
    q = dst->ies;
    oui4 = data_020fe114;
    oui5 = data_020fe118;
    for (i = 0; i < src->count; i++) {
        u8 id = p[0];
        u8 len = p[1];
        if (id == 0x32 || id == 0x2a || id == 0x2f || id == 7 || id == 0x30) {
            int n = len + 2;
            func_020d5368(p, q, n);
            q += n;
            total += (u8)n;
            dst->count++;
        } else if (id == 0xdd) {
            if (func_020d5338(p + 2, &oui4, 4) == 0 || func_020d5338(p + 2, &oui5, 5) == 0) {
                int n = len + 2;
                func_020d5368(p, q, n);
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
