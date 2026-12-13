#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 key;
    void *found;
} UnkStruct_020a9ee0;

s32 func_020a9eb4(s32 p0, u8 *p1, u8 *p2);
BOOL func_020a9e84(void *p, void *cb, void *arg);

void *func_020a9ee0(void *p, s32 key) {
    UnkStruct_020a9ee0 s;
    s.key = key;
    s.found = NULL;
    func_020a9e84(p, func_020a9eb4, &s);
    return s.found;
}

#pragma thumb reset
