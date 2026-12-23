#include <nitro/types.h>
#include "w16/res.h"

#pragma thumb on

extern u8 data_021090cc[];
void Debug_Printf(void *p, char *name);

BOOL iSAudioHeapMan_ClearHeap(s32 hash) {
    u32 i;
    UnkResMgr_w16 *m = &gAudioHeapMan;
    u32 n = m->count;
    for (i = 0; i < n; i++) {
        UnkRes_w16 *r = m->items[i];
        if (hash == r->hash) {
            if (r->loaded == 1) {
                Debug_Printf(data_021090cc, r->name);
                return TRUE;
            }
            r->fc = r->f4;
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset
