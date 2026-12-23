// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020069f8_Entry {
    u32 unk0;
    void *unk4;
} UnkStruct_020069f8_Entry;

typedef struct UnkStruct_020069f8 {
    UnkStruct_020069f8_Entry e[7];
} UnkStruct_020069f8;

extern UnkStruct_020069f8 kBackupChipNames;

void SaveCard_unk_020069f8(void) {
    UnkStruct_020069f8 tbl = kBackupChipNames;
    s32 i;
    for (i = 0; tbl.e[i].unk4 != NULL; i++) {
    }
}

#pragma thumb reset
