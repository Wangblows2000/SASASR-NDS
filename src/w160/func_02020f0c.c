#include <nitro/types.h>
#include <w6/olist.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x1c];
    s32 key;
} UnkInfo_02020f0c;

typedef struct {
    UnkInfo_02020f0c *base;
    s32 n;
} UnkTable_02020f0c;

typedef struct {
    u8 pad0[0x50];
    s32 idx;
} UnkObj_02020f0c;

extern u8 *data_027e0070;

void func_02020f0c(UnkObjList_02020ee8 *p, UnkObj_02020f0c *obj) {
    s32 i;
    s32 key;
    s32 count;
    s32 j;
    count = p->count;
    if (count >= 100) {
        return;
    }
    if ((*(UnkTable_02020f0c **)(data_027e0070 + 0x2658))->n > 1) {
        key = (*(UnkTable_02020f0c **)(data_027e0070 + 0x2658))->base[obj->idx].key;
        for (i = 0; i <= count; i++) {
            if (i == count || key < (*(UnkTable_02020f0c **)(data_027e0070 + 0x2658))->base[((UnkObj_02020f0c *)p->items[i])->idx].key) {
                for (j = count; j > i; j--) {
                    p->items[j] = p->items[j - 1];
                }
                p->items[i] = obj;
                break;
            }
        }
        p->count++;
    } else {
        p->items[p->count++] = obj;
    }
}

#pragma thumb reset
