#include <nitro/types.h>
#include <w44/sndplayer.h>

#pragma thumb on

void func_020c78dc(void *p);

void *func_020c6a84(int idx, W44Player *player) {
    W44HeapNode *node = (W44HeapNode *)func_020c02f0(data_02126808[idx].list1, NULL);
    if (node == NULL) {
        return NULL;
    }
    func_020c02b4(data_02126808[idx].list1, node);
    node->player = player;
    player->node = node;
    func_020c78dc(node->data);
    return node->data;
}

#pragma thumb reset
