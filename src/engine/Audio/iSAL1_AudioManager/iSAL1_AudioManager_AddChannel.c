#include <nitro/types.h>

typedef struct {
    u8 pad0[0x30];
    void **arr;
    s32 count;
    s32 cap;
    s32 cur;
} UnkStruct_02057c34;

extern u8 data_0210943c[];
s32 iSAL1_Item_GetId(void *p);
void Debug_Printf(void *p, ...);

static inline BOOL next_02057c34(UnkStruct_02057c34 *o, s32 *pos) {
    s32 i = ++*pos;
    for (; *pos < o->cap; ++*pos) {
        if (o->arr[i]) { o->cur = i; return TRUE; }
    }
    return FALSE;
}
static inline void *get_02057c34(UnkStruct_02057c34 *o) {
    if (o->cur < 0) {
        return NULL;
    }
    return o->arr[o->cur];
}

static inline void add_02057c34(UnkStruct_02057c34 *o, void *item) {
    s32 i;
    if (o->count >= o->cap / 4 * 3) {
        Debug_Printf(data_0210943c, o->count + 1, o->cap);
    }
    for (i = 0; i < o->cap; i++) {
        if (o->arr[i] == NULL) { o->arr[i] = item; o->count++; return; }
    }
}
#pragma thumb on
s32 iSAL1_AudioManager_AddChannel(UnkStruct_02057c34 *o, void *item) {
    if (item == NULL) {
        return 1;
    }
    o->cur = -1;
    while (next_02057c34(o, &o->cur)) {
        if (iSAL1_Item_GetId(get_02057c34(o)) == iSAL1_Item_GetId(item)) {
            return 1;
        }
    }
    add_02057c34(o, item);
    return 0;
}
#pragma thumb reset
