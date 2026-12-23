#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    void *owner;
} UnkNode_020c894c;

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
UnkNode_020c894c *NNS_FndGetNextListObject(void *list, UnkNode_020c894c *n);
void NNS_FndRemoveListObject(void *list, UnkNode_020c894c *n);
void FreeCommandBuffer(UnkNode_020c894c *n);

void RemoveCommandByPlayer(void *list, void *owner) {
    u32 en = OS_DisableInterrupts();
    UnkNode_020c894c *n = NNS_FndGetNextListObject(list, 0);
    while (n != 0) {
        UnkNode_020c894c *next = NNS_FndGetNextListObject(list, n);
        if (n->owner == owner) {
            NNS_FndRemoveListObject(list, n);
            FreeCommandBuffer(n);
        }
        n = next;
    }
    OS_RestoreInterrupts(en);
}

#pragma thumb reset
