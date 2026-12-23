// cc: 2.0/sp2p3
#include <nitro/types.h>

typedef struct {
    void *f0;
    void *f4;
    void *f8;
    u32 fc;
    u8 *f10;
    u32 f14;
    u8 *f18;
    u32 f1c;
    void *f20;
} UnkStruct_02118bac;

extern UnkStruct_02118bac sModsFastMem;
extern u8 kModsPixelClampTable[];

void MIi_CpuCopyFast(void *dst, const void *src, u32 size);

void *Mods_GetPixelClampTable(void) {
    if (sModsFastMem.f20 == NULL) {
        if (sModsFastMem.fc >= 0x180) {
            sModsFastMem.f20 = sModsFastMem.f10;
            MIi_CpuCopyFast(kModsPixelClampTable, sModsFastMem.f10, 0x180);
            sModsFastMem.f10 += 0x180;
            sModsFastMem.fc -= 0x180;
        } else {
            return kModsPixelClampTable;
        }
    }
    return sModsFastMem.f20;
}
