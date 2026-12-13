#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0208ef38 { u8 pad0[0x14]; s32 id; struct UnkStruct_0208ef38 *next; } UnkStruct_0208ef38;
extern UnkStruct_0208ef38 *data_0212040c;

UnkStruct_0208ef38 *func_0208ef38(s32 id) {
    UnkStruct_0208ef38 *p;
    p = data_0212040c;
    while (p != 0 && p->id != id) {
        p = p->next;
    }
    return p;
}

#pragma thumb reset
