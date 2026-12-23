#include <nitro/types.h>

typedef struct UnkStruct_020dcdf4 {
    u32 f0;
    void (*cb)(struct UnkStruct_020dcdf4 *s, u32 a, u32 b); /* 0x04 */
    void *obj;                                             /* 0x08 */
    void (*method)(void *obj, u32 b);                      /* 0x0c */
} UnkStruct_020dcdf4;

#pragma thumb on

void WFSi_ParentRequestRom(UnkStruct_020dcdf4 *s, u32 b) {
    if (s->obj != NULL) {
        s->method(s->obj, b);
    } else if (s->cb != NULL) {
        s->cb(s, 0, b);
    }
}

#pragma thumb reset
