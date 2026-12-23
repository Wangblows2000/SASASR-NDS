// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Graphics/Ui/UiTextureList.h"

#pragma thumb on

extern "C" void UiVramUpload_Assign(UiVramUpload *d, const UiVramUpload *s) {
    d->buffer = s->buffer;
    d->src = s->src;
    d->addr = s->addr;
    d->size = s->size;
    d->vramKey = s->vramKey;
    d->freeAfter = s->freeAfter;
}

#pragma thumb reset
