#include <nitro/types.h>
#include <w44/sndplayer.h>

#pragma thumb on

void NNS_SndHeapClear(void *p);

void *NNSi_SndPlayerAllocHeap(int idx, W44Player *player) {
    W44HeapNode *node = (W44HeapNode *)NNS_FndGetNextListObject(sPlayer[idx].list1, NULL);
    if (node == NULL) {
        return NULL;
    }
    NNS_FndRemoveListObject(sPlayer[idx].list1, node);
    node->player = player;
    player->node = node;
    NNS_SndHeapClear(node->data);
    return node->data;
}

#pragma thumb reset
