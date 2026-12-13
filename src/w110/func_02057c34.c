#include <nitro/types.h>

typedef struct {
    u8 pad0[0x30];
    void **arr;
    s32 count;
    s32 cap;
    s32 cur;
} UnkStruct_02057c34;

extern u8 data_0210943c[];
s32 func_02058f90(void *p);
void func_02028d7c(void *p, ...);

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
        func_02028d7c(data_0210943c, o->count + 1, o->cap);
    }
    for (i = 0; i < o->cap; i++) {
        if (o->arr[i] == NULL) { o->arr[i] = item; o->count++; return; }
    }
}
#pragma thumb on
s32 func_02057c34(UnkStruct_02057c34 *o, void *item) {
    if (item == NULL) {
        return 1;
    }
    o->cur = -1;
    while (next_02057c34(o, &o->cur)) {
        if (func_02058f90(get_02057c34(o)) == func_02058f90(item)) {
            return 1;
        }
    }
    add_02057c34(o, item);
    return 0;
}
#pragma thumb reset
