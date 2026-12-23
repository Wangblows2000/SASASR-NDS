// bss: 0x0212b71c-0x0212b744
#include <nitro/types.h>

typedef struct UnkStruct_020dbc2c_Ent {
    u32 id;          /* 0x00 */
    u32 f4;          /* 0x04 */
    u8 pad[0x20];    /* 0x08 */
    struct UnkStruct_020dbc2c_Ent *next; /* 0x28 */
    u8 *data;        /* 0x2c */
} UnkStruct_020dbc2c_Ent;

typedef struct UnkStruct_020dbc2c_Copy {
    u32 id;
    u32 f4;
    u8 pad[0x20];
} UnkStruct_020dbc2c_Copy;

typedef struct UnkStruct_020dbc2c {
    u8 pad[0x2f2];
    s16 stride;                       /* 0x2f2 */
    UnkStruct_020dbc2c_Ent *head;     /* 0x2f4 */
} UnkStruct_020dbc2c;

UnkStruct_020dbc2c_Copy sBlockInfo_wbt = {0};

#pragma thumb on
u8 *WBTi_GetBlockBuffer(UnkStruct_020dbc2c *o, u32 id, s32 k)
{
    UnkStruct_020dbc2c_Ent *e = o->head;
    u8 *r = NULL;
    u32 i = 0;
    if (e != NULL) {
        do {
            if (id < 1000) {
                if (id == i) {
                    sBlockInfo_wbt = *(UnkStruct_020dbc2c_Copy *)e;
                    sBlockInfo_wbt.f4 = *(volatile u32 *)&sBlockInfo_wbt.f4;
                    r = (u8 *)&sBlockInfo_wbt;
                    break;
                }
            } else if (id == e->id) {
                r = e->data;
                break;
            }
            e = e->next;
            i++;
        } while (e != NULL);
    }
    if (r != NULL) {
        r += k * o->stride;
    }
    return r;
}
#pragma thumb reset
