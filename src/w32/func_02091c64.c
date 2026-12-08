#include <nitro/types.h>
#include <w32/ctx.h>

#pragma thumb on

typedef struct {
    u8 pad[0x16];
    u8 unk16;
} UnkStruct_02099a00;

BOOL func_02075744(void);
void *func_02091a04(u32 id);
UnkStruct_02099a00 *func_02099a00(u32 id);
void func_02091e90(s32 a, s32 b, s32 c, u32 d);
void func_020ad6f4(void *p);

s32 func_02091c64(u32 id) {
    void *p;
    UnkStruct_02099a00 *q;
    if (data_02120454.p == NULL || func_02075744() ||
        (data_02120454.p->state != 4 && data_02120454.p->state != 5)) {
        return -1;
    }
    p = func_02091a04(id);
    if (p == NULL) {
        q = func_02099a00(id);
        if (q == NULL) {
            return -2;
        }
        func_02091e90(0, 0, 1, q->unk16);
        return 0;
    }
    func_020ad6f4(p);
    return 0;
}

#pragma thumb reset
