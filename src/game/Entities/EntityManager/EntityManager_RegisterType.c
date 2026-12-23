#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

typedef struct UnkStruct_0200f7f0_Entry {
    UnkStruct_Handle4 key;
    u32 unk4;
    u8 unk8;
} UnkStruct_0200f7f0_Entry;

typedef struct UnkStruct_0200f7f0 {
    u32 unk0;
    UnkStruct_0200f7f0_Entry entries[48];
    s32 count;
} UnkStruct_0200f7f0;

void EntityManager_RegisterType(UnkStruct_0200f7f0 *s, UnkStruct_Handle4 key, u32 b, u8 c) {
    s->entries[s->count].key.v = key.v;
    s->entries[s->count].unk4 = b;
    s->entries[s->count].unk8 = c;
    s->count++;
}

#pragma thumb reset
