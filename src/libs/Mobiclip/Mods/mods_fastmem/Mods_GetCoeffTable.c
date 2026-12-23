// cc: 2.0/sp2p3
#include <nitro/types.h>

typedef struct {
    u8 pad0[4];
    void *f4;
    void *f8;
    u32 fc;
    u8 *f10;
    u32 f14;
    u8 *f18;
} UnkStruct_02118bac;

extern UnkStruct_02118bac sModsFastMem;
extern u8 kModsCoeffTableA[];

void MIi_CpuCopyFast(void *dst, const void *src, u32 size);

void *Mods_GetCoeffTable(void) {
    if (sModsFastMem.f4 == NULL) {
        if (sModsFastMem.fc >= 0x2100) {
            sModsFastMem.f4 = sModsFastMem.f10;
            MIi_CpuCopyFast(kModsCoeffTableA, sModsFastMem.f10, 0x2100);
            sModsFastMem.f10 += 0x2100;
            sModsFastMem.fc -= 0x2100;
        } else {
            return kModsCoeffTableA;
        }
    }
    return sModsFastMem.f4;
}
