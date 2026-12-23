#include <nitro/types.h>
#include "w57/resalloc.h"

extern char data_021091ec[];

#pragma thumb on
s32 iSAudioHeapMan_AllocSram(u32 size, u32 align) {
    UnkRes_w16 *r = gAudioHeapMan.f4;
    if (r != NULL) {
        Debug_Printf(data_021091ec, size, r->f8 - (r->fc - r->f4));
        return ResAlloc_w57(gAudioHeapMan.f4, size, align);
    }
    return 0;
}
#pragma thumb reset
