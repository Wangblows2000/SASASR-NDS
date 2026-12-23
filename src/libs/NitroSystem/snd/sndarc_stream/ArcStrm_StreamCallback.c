#include <nitro/types.h>

typedef struct {
    u8 pad0[0x124];
    s32 count;
} UnkOwner_020c8a84;

typedef struct {
    u8 pad0[8];
    UnkOwner_020c8a84 *owner;
    s32 type;
    s32 num;
    u32 items[6];
    s32 arg;
} UnkNode_020c8a84;

typedef struct {
    s32 initialized;
    u8 *heap;
} UnkStrmMgr_020c8a84;

extern u8 data_021288d0[];
extern u8 sStrmThread[];
extern UnkStrmMgr_020c8a84 sState_sndarc_stream;

UnkNode_020c8a84 *NNS_FndGetNextListObject(void *list, UnkNode_020c8a84 *prev);
void NNS_FndRemoveListObject(void *list, UnkNode_020c8a84 *node);
void NNS_FndAppendListObject(void *list, UnkNode_020c8a84 *node);
void MI_CpuFill8(u32 item, s32 a, s32 b);
void FreeCommandBuffer(UnkNode_020c8a84 *node);
UnkNode_020c8a84 *AllocCommandBuffer(void);
void OS_WakeupThread(void *ev);

#pragma thumb on
void ArcStrm_StreamCallback(s32 type, s32 num, const u32 *items, s32 arg, s32 unused, UnkOwner_020c8a84 *owner)
{
    UnkNode_020c8a84 *node;
    s32 i;
    u8 *base;

    if (owner->count >= 2) {
        for (node = NNS_FndGetNextListObject(data_021288d0, NULL); node != NULL; node = NNS_FndGetNextListObject(data_021288d0, node)) {
            if (node->owner == owner) {
                break;
            }
        }
        for (i = 0; i < node->num; i++) {
            MI_CpuFill8(node->items[i], 0, node->arg);
        }
        NNS_FndRemoveListObject(data_021288d0, node);
        owner->count--;
        FreeCommandBuffer(node);
    }
    node = AllocCommandBuffer();
    node->owner = owner;
    node->type = type;
    node->num = num;
    for (i = 0; i < num; i++) {
        node->items[i] = items[i];
    }
    node->arg = arg;
    base = sStrmThread;
    if (type == 0 && sState_sndarc_stream.heap != NULL) {
        base = sState_sndarc_stream.heap;
    }
    owner->count++;
    NNS_FndAppendListObject(base + 0x10e0, node);
    OS_WakeupThread(base + 0x10c0);
}
#pragma thumb reset
