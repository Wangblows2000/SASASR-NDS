#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02039a00 {
    u8 unk0[0x6c];
    void *items[2];
    s32 count;
} UnkStruct_02039a00;

void Model_DetachAnim(UnkStruct_02039a00 *self, void *item) {
    s32 i;
    s32 n = self->count;
    for (i = 0; i < n; i++) {
        if (self->items[i] == item) {
            s32 last = n - 1; self->items[i] = self->items[last];
            self->count--;
            return;
        }
    }
}

#pragma thumb reset
