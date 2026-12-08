#include <nitro/types.h>
#include <w31/lay.h>

#pragma thumb on

void *func_0208cb98(u32);
void func_0208e3e8(s32, void *);
extern UnkStruct_02120404 *data_02120404;

void func_0208e2fc(s32 idx) {
    UnkNode_0208e2fc *node;
    s32 i;
    if (data_02120404[idx].unk38) {
        for (node = data_02120404[idx].head; node != (UnkNode_0208e2fc *)&data_02120404[idx].unk20; node = node->next) {
            node->fn(node, node->arg);
        }
        for (i = 0; i < data_02120404[idx].unk34; i++) {
            void *p = func_0208cb98(data_02120404[idx].unk4);
            if (p == 0) {
                return;
            }
            func_0208e3e8(idx, p);
        }
    }
}

#pragma thumb reset
