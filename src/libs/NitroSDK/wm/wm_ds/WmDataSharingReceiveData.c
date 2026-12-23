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

void *WmGetSharedDataAddress(UnkCtx_020dfa2c *c, u16 bits, void *data, u32 aid);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
void MIi_CpuCopy16(const void *src, void *dst, u32 size);
void MIi_CpuClear16(u32 v, void *dst, u32 size);

static inline BOOL HasBit(UnkCtx_020dfa2c *c, u16 idx, u16 bit) {
    return (*(u16 *)((u8 *)c + idx * 0x200) & bit) != 0;
}

#pragma thumb on
void WmDataSharingReceiveData(UnkCtx_020dfa2c *c, u32 aid, const void *src) {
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
    dst = WmGetSharedDataAddress(c, bits, c->buf[cur].data, aid);
    if (src != NULL) {
        MIi_CpuCopy16(src, dst, c->size);
    } else {
        MIi_CpuClear16(0, dst, c->size);
    }
    e = OS_DisableInterrupts();
    c->buf[cur].bitmap &= (u16)~bit;
    c->buf[cur].done |= bit;
    OS_RestoreInterrupts(e);
}
#pragma thumb reset
