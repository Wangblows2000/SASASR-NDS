#include <nitro/types.h>

#pragma thumb on
#pragma opt_propagation off

typedef struct {
    u32 type;   /* 0x00 */
    u16 s1;     /* 0x04 */
    u16 e1;     /* 0x06 */
    u16 c1;     /* 0x08 */
    u16 s2;     /* 0x0a */
    u16 e2;     /* 0x0c */
    u16 c2;     /* 0x0e */
    u16 id;     /* 0x10 */
    u16 pad12;
    u32 valid;  /* 0x14 */
} UnkStruct_020c1a00;

typedef struct { u8 pad0[0x100]; u8 oam[0x400]; u8 pad500[0x40]; } UnkMgr_0212417c;
extern UnkMgr_0212417c oamCache_[];
static inline u8 *GetOamBuf(u32 idx) { return oamCache_[idx].oam; }
extern u32 GXi_DmaId;
void DC_InvalidateRange(void *p, u32 size);
void MIi_DmaFill32(u32 ch, void *dst, u32 val, u32 size, u32 flag);
void MIi_CpuClear32(u32 val, void *dst, u32 size);

static inline u32 W69_Size(UnkStruct_020c1a00 *h) {
    BOOL ok = FALSE;
    if (h->c1 <= h->e1 + 1 && h->s1 <= h->e1) ok = TRUE;
    if (ok) return (u16)(h->e1 - h->s1 + 1) * 8;
    return 0;
}

static inline u32 W69_Dma(void) {
    u32 ch = GXi_DmaId;
    if (ch > 3) ch = (u32)-1;
    return ch;
}

void NNS_G2dResetOamManagerBuffer(UnkStruct_020c1a00 *h) {
    if (h->valid) {
        u32 size = W69_Size(h);
        u8 *oam = GetOamBuf(h->type);
        u32 off = h->s1 * 8;
        u32 ch;
        DC_InvalidateRange(oam + off, size);
        ch = W69_Dma();
        if (ch != (u32)-1) {
            MIi_DmaFill32(ch, oam + off, 0xc0, size, 1);
        } else {
            MIi_CpuClear32(0xc0, oam + off, size);
        }
    } else {
        u16 s = h->s1;
        u16 *p = (u16 *)(GetOamBuf(h->type) + s * 8);
        u16 n = h->e1 - h->s1 + 1;
        u16 i;
        i = 0;
        if (n != 0) {
            do {
                *p = 0xc0;
                p += 4;
            } while (++i < n);
        }
    }
    h->c1 = h->s1;
    h->c2 = h->s2;
}

#pragma thumb reset
