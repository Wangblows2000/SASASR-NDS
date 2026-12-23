#include <nitro/types.h>
#include "engine/Movie/Movie.h"
#include "engine/Memory/Heap.h"

#pragma thumb on

void Movie_Alloc(s32 p0) {
    Heap_Alloc(1, p0);
}

void Movie_Free(s32 p0) {
    Heap_Free((void *)1, (void *)p0);
}

void Movie_PlayIntro(void) {
    Movie_Play(data_02107f50, 1);
}

#pragma thumb reset

