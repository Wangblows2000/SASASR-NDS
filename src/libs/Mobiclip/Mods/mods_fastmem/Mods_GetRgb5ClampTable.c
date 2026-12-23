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
extern u8 kModsRgb5ClampTable[];

void MIi_CpuCopyFast(void *dst, const void *src, u32 size);

void *Mods_GetRgb5ClampTable(void) {
    if (sModsFastMem.f0 == NULL) {
        if (sModsFastMem.fc >= 0x300) {
            sModsFastMem.f0 = sModsFastMem.f10;
            MIi_CpuCopyFast(kModsRgb5ClampTable, sModsFastMem.f10, 0x300);
            sModsFastMem.f10 += 0x300;
            sModsFastMem.fc -= 0x300;
        } else {
            return kModsRgb5ClampTable;
        }
    }
    return sModsFastMem.f0;
}
