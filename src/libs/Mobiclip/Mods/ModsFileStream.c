#include <nitro/types.h>
#include "libs/Mobiclip/Mods/ModsFileStream.h"
#include "engine/Movie/Movie.h"

void *ModsFileStream_Alloc(u32 size) {
    return Movie_Alloc(size);
}

void ModsFileStream_Free(void *p) {
    Movie_Free(p);
}

