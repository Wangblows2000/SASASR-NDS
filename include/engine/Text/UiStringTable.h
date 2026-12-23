#ifndef ENGINE_TEXT_UISTRINGTABLE_H
#define ENGINE_TEXT_UISTRINGTABLE_H

#include <nitro/types.h>
#include "base.h"

typedef struct UiStringBlock UiStringBlock;
typedef struct UiStringTable UiStringTable;
typedef struct UnkEnt_020661f4 UnkEnt_020661f4;
typedef struct UnkStruct_020661f4 UnkStruct_020661f4;

struct UiStringTable {
    /* 000 */ UiStringBlock *head;  /* 04 */
    /* 004 */ UiStringBlock *tail;
};

struct UiStringBlock {
    /* 000 */ UiStringBlock *next;
    /* 004 */ UiStringBlock *prev;
    /* 008 */ s32 count;
    /* 00c */ struct { u32 key; const char *text; } entries[];
};

struct UnkEnt_020661f4 { u32 key; u32 val; };

struct UnkStruct_020661f4 {
    struct UnkStruct_020661f4 *next;
    u32 unk4;
    s32 count;
    UnkEnt_020661f4 ents[1];
};

#ifdef __cplusplus
extern "C" {
#endif

void UiStringTable_ctor(u8 *p0);
void UiStringTable_dtor(void);
void UiStringTable_AddBlock(u8 *p0, u8 *p1);
void UiStringTable_RemoveBlock(u8 *p0, u8 *p1);
u32 UiStringTable_FindString(UnkStruct_020661f4 *n, u32 key);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_TEXT_UISTRINGTABLE_H */
