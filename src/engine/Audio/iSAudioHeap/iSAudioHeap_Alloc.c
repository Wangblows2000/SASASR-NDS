#include <nitro/types.h>
#include "w57/resalloc.h"

#pragma thumb on
s32 iSAudioHeap_Alloc(UnkRes_w16 *r, u32 size, u32 align) {
    return ResAlloc_w57(r, size, align);
}
#pragma thumb reset
