#include <nitro/types.h>

#pragma thumb on

extern u8 sRomFatInterface_fs_romfat[];
s32 FSi_ReadMemCallback();
s32 FSi_WriteMemCallback();
void FS_MountArchive(void *arc, void *p, void *tab, u32 n);

typedef struct {
    u32 base;
    u32 fat;
    u32 fat_size;
    u32 fnt;
    u32 fnt_size;
    u32 fat2;
    u32 fnt2;
    u32 unk1c;
    void *read;
    void *write;
} UnkStruct_020cc294;

void FS_LoadArchive(u8 *arc, u32 base, u32 fat, u32 fat_size, u32 fnt, u32 fnt_size, void *read, void *write) {
    UnkStruct_020cc294 *p = (UnkStruct_020cc294 *)(arc + 0x28);
    *(u32 *)(arc + 0x28) = base;
    p->fat_size = fat_size;
    p->fnt_size = fnt_size;
    p->fat = fat;
    p->fnt = fnt;
    p->fnt2 = fnt;
    p->fat2 = fat;
    p->read = read ? read : (void *)FSi_ReadMemCallback;
    p->write = write ? write : (void *)FSi_WriteMemCallback;
    p->unk1c = 0;
    FS_MountArchive(arc, p, sRomFatInterface_fs_romfat, 0);
}

#pragma thumb reset
