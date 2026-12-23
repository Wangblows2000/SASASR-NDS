#include <nitro/types.h>
#include <w46/fs.h>

#pragma thumb on

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
int FS_GetArchiveName(UnkArc_020cabbc *arc);
int STD_CompareNString(int a, const char *b, const char *c);

static inline BOOL isLoaded_020cabbc(UnkArc_020cabbc *arc) {
    BOOL r;
    if (arc->flags & 2) {
        r = TRUE;
    } else {
        r = FALSE;
    }
    return r;
}

UnkArc_020cabbc *FS_FindArchive(const char *name, const char *s) {
    u32 en = OS_DisableInterrupts();
    UnkArc_020cabbc *arc;
    for (arc = sArchiveState_fs_archive.list; arc != 0; arc = arc->next) {
        if (isLoaded_020cabbc(arc) != FALSE) {
            int len = FS_GetArchiveName(arc);
            if (STD_CompareNString(len, name, s) == 0 && s[len] == 0) {
                break;
            }
        }
    }
    OS_RestoreInterrupts(en);
    return arc;
}

#pragma thumb reset
