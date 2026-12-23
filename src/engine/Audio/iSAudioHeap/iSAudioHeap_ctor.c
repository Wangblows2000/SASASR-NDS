#include <nitro/types.h>
#include "w16/res.h"

#pragma thumb on

extern u8 iSAudioHeap_vtable[];
extern u8 data_021090cc[];
void Debug_Printf(void *p, char *name);
void AudioUtil_StrNCpy(char *dst, const char *src, s32 n);
s32 Audio_HashString(char *name);

UnkRes_w16 *iSAudioHeap_ctor(UnkRes_w16 *o, const char *name) {
    o->vtbl = iSAudioHeap_vtable;
    o->f4 = 0;
    o->f8 = 0;
    if (o->loaded == 1) {
        Debug_Printf(data_021090cc, o->name);
    } else {
        o->fc = 0;
    }
    AudioUtil_StrNCpy(o->name, name, 0x20);
    o->hash = Audio_HashString(o->name);
    o->loaded = 0;
    return o;
}

#pragma thumb reset
