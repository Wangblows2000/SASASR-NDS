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

void ghiPostStateCleanup(void *e);
void ghiFreePost(UnkPost_020a13b8 *p);

void ghiPostCleanupState(UnkReq_020a13b8 *r) {
    s32 n;
    s32 i;
    if (r->list != 0) {
        n = ArrayLength(r->list);
        for (i = 0; i < n; i++) {
            ghiPostStateCleanup(ArrayNth(r->list, i));
        }
        ArrayFree(r->list);
        r->list = 0;
    }
    if (r->post != 0 && r->post->unk18 != 0) {
        ghiFreePost(r->post);
        r->post = 0;
    }
}

#pragma thumb reset
