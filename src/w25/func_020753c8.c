#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 w[3];
} UnkStruct_020753c8_id;

typedef struct {
    u32 f0;
    UnkStruct_020753c8_id f4;
    u8 pad10[0xc];
    u32 f1c;
} UnkStruct_020753c8;

void func_020d5174(void *p, s32 v, u32 n);
BOOL func_020751bc(UnkStruct_020753c8 *c);
void func_02074d88(UnkStruct_020753c8_id *p, u32 v);
void func_02074e58(UnkStruct_020753c8_id *p, u32 v);

void func_020753c8(UnkStruct_020753c8 *c, UnkStruct_020753c8_id *id) {
    func_020d5174(id, 0, sizeof(*id));
    if (func_020751bc(c)) {
        func_02074d88(id, c->f1c);
        func_02074e58(id, 3);
        return;
    }
    *id = c->f4;
}

#pragma thumb reset
