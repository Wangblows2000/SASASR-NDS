#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc(void);
void func_020d8410(s32 e);
void func_020d86f4(void);

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
} UnkStruct_020d4530;

void func_020d4530(u8 *obj, u32 a, u32 b, u32 c, u32 d) {
    s32 e = func_020d83fc();
    UnkStruct_020d4530 *p = (UnkStruct_020d4530 *)(obj + 0x30);
    UnkStruct_020d4530 *end = (UnkStruct_020d4530 *)(obj + 0x70);
    for (;; p++) {
        if (p >= end) {
            func_020d86f4();
        }
        if (p->d == 0) {
            p->a = a;
            p->b = b;
            p->c = c;
            p->d = d;
            break;
        }
    }
    func_020d8410(e);
}

#pragma thumb reset
