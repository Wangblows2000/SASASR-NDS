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
extern u8 data_021277f0[];
extern UnkStrmMgr_020c8a84 data_02126e34;

UnkNode_020c8a84 *func_020c02f0(void *list, UnkNode_020c8a84 *prev);
void func_020c02b4(void *list, UnkNode_020c8a84 *node);
void func_020c0224(void *list, UnkNode_020c8a84 *node);
void func_020d5174(u32 item, s32 a, s32 b);
void func_020c89f0(UnkNode_020c8a84 *node);
UnkNode_020c8a84 *func_020c89c4(void);
void func_020d6d60(void *ev);

#pragma thumb on
void func_020c8a84(s32 type, s32 num, const u32 *items, s32 arg, s32 unused, UnkOwner_020c8a84 *owner)
{
    UnkNode_020c8a84 *node;
    s32 i;
    u8 *base;

    if (owner->count >= 2) {
        for (node = func_020c02f0(data_021288d0, NULL); node != NULL; node = func_020c02f0(data_021288d0, node)) {
            if (node->owner == owner) {
                break;
            }
        }
        for (i = 0; i < node->num; i++) {
            func_020d5174(node->items[i], 0, node->arg);
        }
        func_020c02b4(data_021288d0, node);
        owner->count--;
        func_020c89f0(node);
    }
    node = func_020c89c4();
    node->owner = owner;
    node->type = type;
    node->num = num;
    for (i = 0; i < num; i++) {
        node->items[i] = items[i];
    }
    node->arg = arg;
    base = data_021277f0;
    if (type == 0 && data_02126e34.heap != NULL) {
        base = data_02126e34.heap;
    }
    owner->count++;
    func_020c0224(base + 0x10e0, node);
    func_020d6d60(base + 0x10c0);
}
#pragma thumb reset
