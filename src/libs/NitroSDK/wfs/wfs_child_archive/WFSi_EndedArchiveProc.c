#include <nitro/types.h>

extern u32 sIsAccessAfterEnd_wfs_child_archive;

#pragma thumb on

s32 WFSi_EndedArchiveProc(void *p, u32 code) {
    s32 ret = 0x102;
    if (code != 8 && !(code >= 9 && code < 13)) {
        if (sIsAccessAfterEnd_wfs_child_archive == 0) {
            sIsAccessAfterEnd_wfs_child_archive = 1;
        }
        ret = 5;
    }
    return ret;
}

#pragma thumb reset
