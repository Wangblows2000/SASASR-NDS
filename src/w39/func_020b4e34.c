#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 state;
} UnkStruct_020b4e34;

void func_020b3760(UnkStruct_020b4e34 *o);
int func_020b4b7c(UnkStruct_020b4e34 *o);
int func_020b4d54(UnkStruct_020b4e34 *o);

int func_020b4e34(UnkStruct_020b4e34 *o) {
    func_020b3760(o);
    switch (o->state) {
    case 2:
    case 3:
        return func_020b4b7c(o);
    case 0:
        return func_020b4d54(o);
    case 1:
        break;
    }
    return 0;
}

#pragma thumb reset
