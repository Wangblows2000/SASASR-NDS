#include <nitro/types.h>

typedef struct {
    u16 bitmap;
    u16 done;
    u8 data[0x1fc];
} UnkBuf_020dfa2c;

typedef struct {
    UnkBuf_020dfa2c buf[4];
    u8 _800[8];
    u16 cur;          /* 0x808 */
    u8 _80a[4];
    u16 aidBits;      /* 0x80e */
    u16 size;         /* 0x810 */
    u8 _812[0x818 - 0x812];
    u16 mode;         /* 0x818 */
} UnkCtx_020dfa2c;

void *func_020dfbec(UnkCtx_020dfa2c *c, u16 bits, void *data, u32 aid);
u32 func_020d83fc(void);
void func_020d8410(u32 e);
void func_020d5058(const void *src, void *dst, u32 size);
void func_020d5040(u32 v, void *dst, u32 size);

static inline BOOL HasBit(UnkCtx_020dfa2c *c, u16 idx, u16 bit) {
    return (*(u16 *)((u8 *)c + idx * 0x200) & bit) != 0;
}

#pragma thumb on
void func_020dfa2c(UnkCtx_020dfa2c *c, u32 aid, const void *src) {
    u16 bit = 1 << aid;
    u16 bits = c->aidBits;
    u16 cur;
    void *dst;
    u32 e;

    if (!(bits & bit)) {
        return;
    }
    cur = c->cur;
    if (!HasBit(c, cur, bit)) {
        if (c->mode != 1) {
            return;
        }
        cur = (u16)((cur + 1) & 3);
        if (!HasBit(c, cur, bit)) {
            return;
        }
    }
    dst = func_020dfbec(c, bits, c->buf[cur].data, aid);
    if (src != NULL) {
        func_020d5058(src, dst, c->size);
    } else {
        func_020d5040(0, dst, c->size);
    }
    e = func_020d83fc();
    c->buf[cur].bitmap &= (u16)~bit;
    c->buf[cur].done |= bit;
    func_020d8410(e);
}
#pragma thumb reset
