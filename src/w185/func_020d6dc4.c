#include <nitro/types.h>
typedef struct UnkStruct_020d6dc4 {
    u8 pad[0x64];
    u32 state;
    struct UnkStruct_020d6dc4 *next;
} UnkStruct_020d6dc4;
typedef struct { u8 pad[0x24]; UnkStruct_020d6dc4 *list; } UnkStruct_02129708;
extern UnkStruct_02129708 data_02129708;
#pragma thumb on
UnkStruct_020d6dc4 *func_020d6dc4(void) {
    UnkStruct_020d6dc4 *p;
    for (p = data_02129708.list; p != 0 && p->state != 1; p = p->next)
        ;
    return p;
}
#pragma thumb reset
