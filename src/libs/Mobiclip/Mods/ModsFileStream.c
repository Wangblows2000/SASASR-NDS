#include <nitro/types.h>
#include "libs/Mobiclip/Mods/ModsFileStream.h"
#include "engine/Movie/Movie.h"

void ModsFileStream_Alloc(void) {
    ((s32 (*)())Movie_Alloc)();
}

void ModsFileStream_Free(void) {
    ((s32 (*)())Movie_Free)();
}

