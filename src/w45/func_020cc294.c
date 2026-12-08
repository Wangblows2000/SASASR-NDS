#include <nitro/types.h>

#pragma thumb on

extern u8 data_020fe4b8[];
s32 func_020cc260();
s32 func_020cc278();
void func_020cafc0(void *arc, void *p, void *tab, u32 n);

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

void func_020cc294(u8 *arc, u32 base, u32 fat, u32 fat_size, u32 fnt, u32 fnt_size, void *read, void *write) {
    UnkStruct_020cc294 *p = (UnkStruct_020cc294 *)(arc + 0x28);
    *(u32 *)(arc + 0x28) = base;
    p->fat_size = fat_size;
    p->fnt_size = fnt_size;
    p->fat = fat;
    p->fnt = fnt;
    p->fnt2 = fnt;
    p->fat2 = fat;
    p->read = read ? read : (void *)func_020cc260;
    p->write = write ? write : (void *)func_020cc278;
    p->unk1c = 0;
    func_020cafc0(arc, p, data_020fe4b8, 0);
}

#pragma thumb reset
