#include <nitro/types.h>
#include "w16/res.h"

#pragma thumb on

extern char data_0210921c[];
extern char data_0210916c[];
extern char data_02109184[];
extern char data_021091c8[];
extern char data_021091d8[];
extern char data_021091e8[];
void Debug_Printf(const char *fmt, ...);

static inline BOOL IsActive_02056600(UnkRes_w16 *r) {
    if (r == NULL) {
        return FALSE;
    }
    if (gAudioHeapMan.f14 == r) {
        return TRUE;
    }
    if (gAudioHeapMan.f4 == r) {
        return TRUE;
    }
    return FALSE;
}

s32 iSAudioHeapMan_PrintReport(void) {
    u32 i;
    Debug_Printf(data_0210921c);
    for (i = 0; i < gAudioHeapMan.count; i++) {
        UnkRes_w16 *r = gAudioHeapMan.items[i];
        Debug_Printf(data_0210916c, r->name, r->hash);
        Debug_Printf(data_02109184, r->f8, r->fc - r->f4, r->f8 - (r->fc - r->f4), r->f4, r->f4 + r->f8);
        if (r->loaded) {
            Debug_Printf(data_021091c8);
        }
        if (IsActive_02056600(r)) {
            Debug_Printf(data_021091d8);
        }
        Debug_Printf(data_021091e8);
    }
    Debug_Printf(data_021091e8);
    return 0;
}

#pragma thumb reset
