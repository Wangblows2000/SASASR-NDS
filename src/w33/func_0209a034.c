// bss: 0x02120d54-0x02120d5c
#include <nitro/types.h>
#define data_02120d54 data_02120d54_decl
#include <w33/sendq.h>
#undef data_02120d54

#pragma thumb on

void func_020d5088(const void *src, void *dst, u32 size);
W33Queue data_02120d54 = {0};

BOOL func_0209a034(u32 a, const void *src, u32 size) {
    W33QNode **pp = &data_02120d54.head;
    W33QNode *n;
    if ((s32)(data_02120d54.size + size) > 0x8000) {
        return FALSE;
    }
    for (n = data_02120d54.head; n != NULL; n = n->next) {
        pp = &n->next;
    }
    *pp = func_020758c0(4, sizeof(W33QNode));
    if (*pp == NULL) {
        return FALSE;
    }
    (*pp)->buf = func_020758c0(4, size);
    if ((*pp)->buf == NULL) {
        func_020758ec(4, *pp, sizeof(W33QNode));
        *pp = NULL;
        return FALSE;
    }
    (*pp)->unk0 = a;
    (*pp)->size = size;
    (*pp)->next = NULL;
    func_020d5088(src, (*pp)->buf, size);
    data_02120d54.size += size;
    return TRUE;
}

#pragma thumb reset
