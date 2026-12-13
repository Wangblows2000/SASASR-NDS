#include <nitro/types.h>

typedef struct UnkNode_0206d7b4 {
    u32 unk0;
    struct UnkNode_0206d7b4 *next;
} UnkNode_0206d7b4;

#pragma thumb on
UnkNode_0206d7b4 *func_0206d7b4(UnkNode_0206d7b4 **head) {
    UnkNode_0206d7b4 *p = *head;
    for (; p != NULL; p = p->next) {
        if (p->next == NULL) {
            break;
        }
    }
    return p;
}
#pragma thumb reset
