// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
#include <nitro/types.h>
typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 pad8[8];
    u32 f10;
    u8 pad14[0xc];
    u32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2c;
} UnkMat_02069850;
extern const UnkMat_02069850 *sBoundTexture;
void DC_FlushRange(void *p, u32 size);
#define EMIT_02069850(v) do { *(vu32 *)0x04000400 = (v); buf[(*n)++] = (v); } while (0)
void UiDevice_BindTexture(const UnkMat_02069850 *m, u32 *buf, u16 *n) {
    u16 start;
    if (m == sBoundTexture) {
        return;
    }
    start = *n; if (m->f20 != 0) {
        EMIT_02069850(0x2a);
        EMIT_02069850((m->f2c >> 3) | (m->f4 << 26) | (m->f6 << 20) | (m->f7 << 23) | ((m->f5 == 1 ? 1 : 0) << 29));
    }
    if (m->f10 != 0) {
        EMIT_02069850(0x2b);
        EMIT_02069850(m->f28 >> (4 - (m->f4 == 2)));
    }
    if (*n != start) {
        DC_FlushRange(buf + start, (*n - start) * 4);
    }
    sBoundTexture = m;
}
