#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    u8 *owner;
} UnkNode_020c8990;

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
UnkNode_020c8990 *NNS_FndGetNextListObject(void *list, UnkNode_020c8990 *n);
void NNS_FndRemoveListObject(void *list, UnkNode_020c8990 *n);

UnkNode_020c8990 *StrmThread_PopCommand(void *list) {
    u32 en = OS_DisableInterrupts();
    UnkNode_020c8990 *n = NNS_FndGetNextListObject(list, 0);
    if (n != 0) {
        NNS_FndRemoveListObject(list, n);
        (*(s32 *)(n->owner + 0x124))--;
    }
    OS_RestoreInterrupts(en);
    return n;
}

#pragma thumb reset
