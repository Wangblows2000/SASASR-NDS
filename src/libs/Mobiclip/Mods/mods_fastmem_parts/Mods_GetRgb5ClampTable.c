// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/Mobiclip/Mods/mods_fastmem.h"
#include "libs/NitroSDK/mi/mi_memory.h"

void *Mods_GetRgb5ClampTable(void) {
    if (sModsFastMem.rgb5ClampTable == NULL) {
        if (sModsFastMem.dtcmLeft >= 0x300) {
            sModsFastMem.rgb5ClampTable = sModsFastMem.dtcm;
            MIi_CpuCopyFast(kModsRgb5ClampTable, sModsFastMem.dtcm, 0x300);
            sModsFastMem.dtcm += 0x300;
            sModsFastMem.dtcmLeft -= 0x300;
        } else {
            return kModsRgb5ClampTable;
        }
    }
    return (const void *)sModsFastMem.rgb5ClampTable;
}
