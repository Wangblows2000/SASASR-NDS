#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x10];
    s32 x;
    s32 y;
} UnkObj_0200cc04;

typedef struct {
    u8 active;
    u8 pad1[3];
    s32 type;
    u8 pad8[8];
    UnkObj_0200cc04 *obj;
} UnkItem_0200cc04;

typedef struct {
    struct {
        u8 pad[0x10];
        void *obj;
    } *head;
    u8 pad4[0x18];
    s32 count;
    s32 cap;
    UnkItem_0200cc04 **items;
} UnkStruct_0200cc04;

void func_0203d2ec(void *);
void func_020d0cd8(void *base, s32 n, s32 size, void *cmp, s32 x);
s32 func_0200cb44(const void *, const void *);

void func_0200cc04(UnkStruct_0200cc04 *p) {
    s32 i;
    UnkItem_0200cc04 *it;
    if (p->head != NULL && p->head->obj != NULL) {
        func_0203d2ec(p->head->obj);
    }
    if (p->count > 0) {
        func_020d0cd8(p->items, p->count, 4, func_0200cb44, 0);
        for (i = 0; i < p->count; i++) {
            /* byte offset kept in the result pointer: gives ldr [base, offset] order */
            it = (UnkItem_0200cc04 *)(i << 2);
            it = *(UnkItem_0200cc04 **)((u32)p->items + (u32)it);
            if (it->active) {
                UnkObj_0200cc04 *o = it->obj;
                s32 x = o->x;
                s32 y = o->y;
                if (x >= 0 && x <= 0x100000) {
                    if (it->type != 7) {
                        if (y >= 0xd0000 && y <= 0x180000 && o != NULL) {
                            func_0203d2ec(o);
                        }
                    } else {
                        if (y >= 0xd9000 && y <= 0x180000 && o != NULL) {
                            func_0203d2ec(o);
                        }
                    }
                }
            }
        }
    }
}

#pragma thumb reset
