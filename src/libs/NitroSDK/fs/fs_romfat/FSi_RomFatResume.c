#include <nitro/types.h>
typedef struct { u8 pad[8]; void *arg; u8 pad2[0x3c]; } UnkStruct_020cc07c;
void FS_InitFile(UnkStruct_020cc07c *o);
s32 FSi_TranslateCommand(UnkStruct_020cc07c *o, s32 cmd, s32 n);
#pragma thumb on
void FSi_RomFatResume(void *arg) {
    UnkStruct_020cc07c s;
    FS_InitFile(&s);
    s.arg = arg;
    FSi_TranslateCommand(&s, 0xc, 0);
}
#pragma thumb reset
