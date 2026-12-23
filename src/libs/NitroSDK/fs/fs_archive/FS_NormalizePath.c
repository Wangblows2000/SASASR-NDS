#include <nitro/types.h>
#include <w46/fs.h>

#pragma thumb on

extern char sCurrentDirPath_fs_archive[];
extern const char data_02113a64[];

int FSi_CopyPathPart(char *dst, int n, const char *src, int max, BOOL *over);
UnkArc_020cabbc *FS_FindArchive(const char *name, int len);
int FSi_DecrementSjisPositionToSlash(char *buf, int pos);
int FSi_TrimSjisTrailingSlash(char *path);

static inline BOOL IsSep_020cacc4(u32 c) {
    BOOL r = TRUE;
    if (c != '/' && c != '\\') {
        r = FALSE;
    }
    return r;
}

static inline BOOL IsLead_020cacc4(const char *s) {
    BOOL r = FALSE;
    if ((u32)(((u8)s[0] ^ 0x20) - 0xa1) < 0x3c) {
        if (s[1] != 0x7f && (u8)(s[1] - 0x40) <= 0xbc) {
            r = TRUE;
        }
    }
    return r;
}

UnkArc_020cabbc *FS_NormalizePath(const char *path, u32 *id, char *buf) {
    UnkArc_020cabbc *arc;
    BOOL over;
    int pos;
    int i;

    pos = 0;
    over = FALSE;
    if (sArchiveState_fs_archive.arc == 0) {
        sArchiveState_fs_archive.arc = sArchiveState_fs_archive.list;
        sArchiveState_fs_archive.dirId = 0;
        sArchiveState_fs_archive.pos = 0;
        sArchiveState_fs_archive.pad0a = 0;
        sCurrentDirPath_fs_archive[0] = 0;
    }
    if ((u8)path[0] == '/' || (u8)path[0] == '\\') {
        path++;
        arc = sArchiveState_fs_archive.arc;
        if (id != 0) {
            *id = 0;
        }
    } else {
        i = 0;
        for (;;) {
            u32 c = (u8)path[i];
            if (c == 0 || c == '/' || c == '\\') {
                arc = sArchiveState_fs_archive.arc;
                if (id != 0) {
                    *id = sArchiveState_fs_archive.dirId;
                }
                if (buf != 0 && sArchiveState_fs_archive.dirId == 0 && sCurrentDirPath_fs_archive[0] != 0) {
                    pos += FSi_CopyPathPart(buf, 0x104, sCurrentDirPath_fs_archive, 0x104, &over);
                    pos += FSi_CopyPathPart(buf + pos, 0x104 - pos, data_02113a64, 1, &over);
                }
                break;
            } else if (c == ':') {
                arc = FS_FindArchive(path, i);
                path += i + 1;
                if ((u8)path[0] == '/' || (u8)path[0] == '\\') {
                    path++;
                }
                if (id != 0) {
                    *id = 0;
                }
                break;
            } else {
                i = i + 1 + (((c ^ 0x20) - 0xa1) < 0x3c ? 1 : 0);
            }
        }
    }
    if (buf != 0) {
        i = 0;
        while (!over) {
            char c = path[i];
            if (c != 0 && !IsSep_020cacc4((u8)c)) {
                i += IsLead_020cacc4(&path[i]) ? 2 : 1;
            } else {
                if (i == 0 || (i == 1 && path[0] == '.')) {
                } else if (i == 2 && path[0] == '.' && path[1] == '.') {
                    if (pos > 0) {
                        pos--;
                    }
                    pos = FSi_DecrementSjisPositionToSlash(buf, pos) + 1;
                } else {
                    pos += FSi_CopyPathPart(buf + pos, 0x104 - pos, path, i, &over);
                    if (c != 0) {
                        pos += FSi_CopyPathPart(buf + pos, 0x104 - pos, data_02113a64, 1, &over);
                    }
                }
                if (c == 0) {
                    break;
                }
                path += i + 1;
                i = 0;
            }
        }
        buf[pos] = 0;
        FSi_TrimSjisTrailingSlash(buf);
    }
    if (over) {
        arc = 0;
    }
    return arc;
}

#pragma thumb reset
