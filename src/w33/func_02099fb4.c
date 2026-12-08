#include <nitro/types.h>
#include <w33/sendq.h>

#pragma thumb on

typedef s32 (*W33SendCb)(u32, void *, u32, s32);

BOOL func_02099fb4(W33SendCb cb) {
    W33QNode *n;
    s32 i;
    for (n = data_02120d54.head; n != NULL; n = n->next) {
        for (i = 0; i < 3; i++) {
            if (cb(n->unk0, n->buf, n->size, 1) == 0) {
                data_02120d54.size -= n->size;
                func_020758ec(4, n->buf, n->size);
                n->buf = NULL;
                n->size = 0;
                n->unk0 = 0;
                break;
            }
        }
        if (i == 3) {
            break;
        }
    }
    for (n = data_02120d54.head; n != NULL; n = data_02120d54.head) {
        if (n->buf != NULL) {
            break;
        }
        data_02120d54.head = n->next;
        func_020758ec(4, n, 0);
    }
    return data_02120d54.head == NULL;
}

#pragma thumb reset
