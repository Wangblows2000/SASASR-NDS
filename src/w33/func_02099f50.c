#include <nitro/types.h>
#include <w33/sendq.h>

#pragma thumb on

void func_02099f50(void) {
    W33QNode *n;
    while ((n = data_02120d54.head) != NULL) {
        data_02120d54.head = n->next;
        func_020758ec(4, n->buf, n->size);
        func_020758ec(4, n, 0);
    }
    data_02120d54.head = NULL;
    data_02120d54.size = 0;
}

#pragma thumb reset
