#include <nitro/types.h>

typedef struct {
    u32 lo : 8;
    u32 val : 4;
    u32 hi : 20;
    s32 type;
} UnkMsg_02032050;

typedef struct {
    u8 pad0[0x790];
    s32 f790;
} UnkMgr_02032050;

extern UnkMgr_02032050 *data_027e006c;

#pragma thumb on
void func_02032050(void *unused, UnkMsg_02032050 *m)
{
    switch (m->type) {
    case 0xca:
    case 0xcb:
    case 0xcc:
        break;
    case 0xcd:
        data_027e006c->f790 = m->val;
        break;
    case 0xce:
    case 0xcf:
        break;
    }
}
#pragma thumb reset
