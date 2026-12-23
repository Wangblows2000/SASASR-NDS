// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

typedef struct {
    u32 key;
    u32 f4;
    u32 f8;
    u32 fc;
} UnkStruct_0206316c_Ent;

typedef struct UnkStruct_0206316c_Node {
    struct UnkStruct_0206316c_Node *next;
    struct UnkStruct_0206316c_Node *prev;
    u32 count;
    UnkStruct_0206316c_Ent ent[1];
} UnkStruct_0206316c_Node;

typedef struct {
    UnkStruct_0206316c_Node *head;
    UnkStruct_0206316c_Node *tail;
} UnkStruct_0206316c;

extern u32 gUiCurrentPackage;

#pragma thumb on
void UiObjectDefList_AddBlock(UnkStruct_0206316c *l, UnkStruct_0206316c_Node *n) {
    UnkStruct_0206316c_Ent *e;
    u32 i;
    if (l->head == NULL) {
        l->head = n;
        l->tail = n;
        n->next = NULL;
        n->prev = NULL;
    } else {
        n->next = l->head;
        n->prev = NULL;
        l->head->prev = n;
        l->head = n;
    }
    e = n->ent;
    for (i = 0; i < n->count; i++) {
        e->fc = gUiCurrentPackage;
        e++;
    }
}
#pragma thumb reset
