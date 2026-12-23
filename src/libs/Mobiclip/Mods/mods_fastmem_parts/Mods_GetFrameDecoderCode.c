// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "base.h"

typedef struct UnkStruct_02118bac UnkStruct_02118bac;

struct UnkStruct_02118bac {
    u8 pad0[4];
    void *f4;
    void *f8;
    u32 fc;
    u8 *f10;
    u32 f14;
    u8 *f18;
};

extern UnkStruct_02118bac sModsFastMem;
extern u8 kModsFrameDecoderCode[];

void MIi_CpuCopyFast(void *dst, const void *src, u32 size);

void *Mods_GetFrameDecoderCode(void) {
    if (sModsFastMem.f8 == NULL) {
        if (sModsFastMem.f14 >= 0x659c) {
            sModsFastMem.f8 = sModsFastMem.f18;
            MIi_CpuCopyFast(kModsFrameDecoderCode, sModsFastMem.f18, 0x659c);
            sModsFastMem.f18 += 0x659c;
            sModsFastMem.f14 -= 0x659c;
        } else {
            return kModsFrameDecoderCode;
        }
    }
    return sModsFastMem.f8;
}
