#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 b[0x20]; } UnkStruct_020ad97c_k;
typedef struct { u8 pad0[0xc]; s32 state; u8 pad10[0x68 - 0x10]; UnkStruct_020ad97c_k key; } UnkStruct_020ad97c;

BOOL func_020ad804(UnkStruct_020ad97c *);
void func_020acc30(UnkStruct_020ad97c_k *, const void *);
void func_020acba0(UnkStruct_020ad97c_k *);
BOOL func_020ae6dc(UnkStruct_020ad97c *, UnkStruct_020ad97c_k *, UnkStruct_020ad97c_k *);

BOOL func_020ad97c(UnkStruct_020ad97c *o, const u8 *data, s32 len) {
    UnkStruct_020ad97c_k peer;
    UnkStruct_020ad97c_k mine;
    if (o->state != 2) return func_020ad804(o) ? TRUE : FALSE;
    if (len < 0x20) return func_020ad804(o) ? TRUE : FALSE;
    func_020acc30(&peer, data);
    func_020acba0(&mine);
    func_020acc30(&o->key, &mine);
    if (!func_020ae6dc(o, &peer, &mine)) return FALSE;
    o->state = 3;
    return TRUE;
}

#pragma thumb reset
