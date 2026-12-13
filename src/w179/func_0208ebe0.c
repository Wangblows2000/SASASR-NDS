#include <nitro/types.h>

#pragma thumb on

typedef struct { void *head; s32 count; } UnkStruct_0212040c;
extern UnkStruct_0212040c data_0212040c;
void func_020a0d54(void);

BOOL func_0208ebe0(void) {
    func_020a0d54();
    data_0212040c.count++;
    return TRUE;
}

#pragma thumb reset
