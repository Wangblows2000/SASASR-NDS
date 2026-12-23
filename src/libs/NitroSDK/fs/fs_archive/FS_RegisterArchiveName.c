// bss: 0x0212924c-0x0212925c
#include <nitro/types.h>
#include <w46/fs.h>

#pragma thumb on

UnkFsCur_0212924c sArchiveState_fs_archive = {0};
extern char sLongArchiveNames_fs_archive[16][16];
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
UnkArc_020cabbc *FS_FindArchive(const char *name, u32 len);
void STD_CopyLString(char *dst, const char *src, u32 n);
void OS_Terminate(void);

BOOL FS_RegisterArchiveName(UnkArc_020cabbc *arc, const char *name, u32 len) {
    BOOL ret = FALSE;
    u32 en = OS_DisableInterrupts();
    if (FS_FindArchive(name, len) == 0) {
        UnkArc_020cabbc *p = sArchiveState_fs_archive.list;
        UnkArc_020cabbc **pp = &sArchiveState_fs_archive.list;
        while (p != 0) {
            pp = &p->next;
            p = p->next;
        }
        *pp = arc;
        if (len <= 3) {
            arc->name = 0;
            STD_CopyLString((char *)&arc->name, name, len + 1);
        } else if (len <= 15) {
            int i;
            for (i = 0;; i++) {
                if (i >= 16) {
                    OS_Terminate();
                } else if (sLongArchiveNames_fs_archive[i][0] == 0) {
                    char *s = sLongArchiveNames_fs_archive[i];
                    STD_CopyLString(s, name, len + 1);
                    arc->name = (u32)s;
                    break;
                }
            }
        } else {
            OS_Terminate();
        }
        arc->flags |= 1;
        ret = TRUE;
    }
    OS_RestoreInterrupts(en);
    return ret;
}

void FS_ReleaseArchiveName(UnkArc_020cabbc *arc) {
    if (arc == sArchiveState_fs_archive.list) {
        OS_Terminate();
    }
    if (arc->name != 0) {
        u32 en = OS_DisableInterrupts();
        UnkArc_020cabbc *p = sArchiveState_fs_archive.list;
        UnkArc_020cabbc **pp = &sArchiveState_fs_archive.list;
        while (p != 0) {
            if (p == arc) {
                *pp = p->next;
                break;
            }
            pp = &p->next;
            p = p->next;
        }
        if (((s8 *)arc)[3] != 0) {
            *(char *)arc->name = 0;
        }
        arc->name = 0;
        arc->next = 0;
        arc->flags &= ~1;
        if (sArchiveState_fs_archive.arc == arc) {
            sArchiveState_fs_archive.arc = 0;
        }
        OS_RestoreInterrupts(en);
    }
}

#pragma thumb reset
