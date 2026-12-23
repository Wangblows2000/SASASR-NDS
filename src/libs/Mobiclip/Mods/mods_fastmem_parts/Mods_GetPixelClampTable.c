// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/Mobiclip/Mods/mods_fastmem.h"
#include "libs/NitroSDK/mi/mi_memory.h"

void *Mods_GetPixelClampTable(void) {
    if (sModsFastMem.pixelClampTable == NULL) {
        if (sModsFastMem.dtcmLeft >= 0x180) {
            sModsFastMem.pixelClampTable = sModsFastMem.dtcm;
            MIi_CpuCopyFast(kModsPixelClampTable, sModsFastMem.dtcm, 0x180);
            sModsFastMem.dtcm += 0x180;
            sModsFastMem.dtcmLeft -= 0x180;
        } else {
            return kModsPixelClampTable;
        }
    }
    return (const void *)sModsFastMem.pixelClampTable;
}
