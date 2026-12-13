#include <nitro/types.h>
#include "w187/sndcmd.h"

void func_020d8478(u32 n);

#pragma thumb on
W187SndCmd *func_020d937c(u32 flags) {
    W187SndCmd *cmd;
    W187SndCmd *tail;
    u32 e = func_020d83fc();
    if (flags & 1) {
        while (func_020d9828() == data_02129b64.tag) {
            func_020d8410(e);
            func_020d8478(50);
            e = func_020d83fc();
        }
    } else if (func_020d9828() == data_02129b64.tag) {
        func_020d8410(e);
        return NULL;
    }
    cmd = data_02129b88[data_02129b64.rd];
    if (++data_02129b64.rd > 8) {
        data_02129b64.rd = 0;
    }
    tail = cmd;
    while (tail->next != NULL) {
        tail = tail->next;
    }
    if (data_02129b64.freeTail != NULL) {
        data_02129b64.freeTail->next = cmd;
    } else {
        data_02129b64.freeHead = cmd;
    }
    data_02129b64.freeTail = tail;
    data_02129b64.count--;
    data_02129b64.tag++;
    func_020d8410(e);
    return cmd;
}
#pragma thumb reset
