#include <nitro/types.h>

typedef struct {
    u32 w[0x12];
} File_02034240;

typedef struct {
    u8 pad0[0x10];
    u32 len;
    char name[0x80];
} Entry_02034240;

typedef struct {
    u8 pad0[0x1c];
    char **names;
    s32 count;
} List_02034240;

extern const char data_02107188[];
extern const char data_02107190[];
extern const char data_0210719c[];

void FS_InitFile(File_02034240 *f);
BOOL FS_FindDir(File_02034240 *f, const char *path);
BOOL FS_ReadDir(File_02034240 *f, Entry_02034240 *e);
BOOL FS_RewindDir(File_02034240 *f);
void *_Znam(u32 size);
char *STD_CopyString(char *d, const char *s);
int STD_CompareString(const char *a, const char *b);

#pragma thumb on

void TrackTable_ScanTrackFolders(List_02034240 *self)
{
    File_02034240 dir;
    Entry_02034240 ent;
    s32 i;

    self->count = 0;
    FS_InitFile(&dir);
    FS_FindDir(&dir, data_02107188);
    while (FS_ReadDir(&dir, &ent)) {
        self->count++;
    }
    FS_RewindDir(&dir);
    self->names = (char **)_Znam(self->count * 4);
    i = 0;
    while (FS_ReadDir(&dir, &ent)) {
        self->names[i] = (char *)_Znam(ent.len + 1);
        STD_CopyString(self->names[i], ent.name);
        i++;
    }
    for (i = 0; i < self->count; i++) {
        if (i > 0 && STD_CompareString(self->names[i], data_02107190) == 0) {
            char *t = self->names[i];
            self->names[i] = self->names[0];
            self->names[0] = t;
            break;
        }
    }
    {
        const char *name = data_0210719c;
        for (i = 0; i < self->count; i++) {
            if (STD_CompareString(self->names[i], name) == 0) {
                s32 last = self->count - 1;
                self->names[i] = self->names[last];
                self->count--;
                return;
            }
        }
    }
}

#pragma thumb reset
