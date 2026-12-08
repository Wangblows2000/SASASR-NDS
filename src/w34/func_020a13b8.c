#include <nitro/types.h>
#include "w33/darr.h"

#pragma thumb on

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} UnkPost_020a13b8;

typedef struct {
    u8 pad0[0x160];
    UnkPost_020a13b8 *post;     /* 0x160 */
    W33Arr *list;               /* 0x164 */
} UnkReq_020a13b8;

void func_020a1294(void *e);
void func_020a0f20(UnkPost_020a13b8 *p);

void func_020a13b8(UnkReq_020a13b8 *r) {
    s32 n;
    s32 i;
    if (r->list != 0) {
        n = func_0209ae5c(r->list);
        for (i = 0; i < n; i++) {
            func_020a1294(func_0209ae60(r->list, i));
        }
        func_0209ae30(r->list);
        r->list = 0;
    }
    if (r->post != 0 && r->post->unk18 != 0) {
        func_020a0f20(r->post);
        r->post = 0;
    }
}

#pragma thumb reset
