#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 count;
    u8 pad1;
    u16 max;
    u32 size;
} UnkHeapInfo_020c7f68;

void func_020c74ec(void);
UnkHeapInfo_020c7f68 *func_020c7674(int idx);
void func_020c66b4(int idx, u32 count);
void func_020c66c8(int idx, u32 max);
BOOL func_020c66d8(u32 idx, void *heap, u32 size);

BOOL func_020c7f68(void *heap) {
    int i;
    func_020c74ec();
    for (i = 0; i < 32; i++) {
        UnkHeapInfo_020c7f68 *info = func_020c7674(i);
        if (info != NULL) {
            func_020c66b4(i, info->count);
            func_020c66c8(i, info->max);
            if (info->size != 0 && heap != NULL) {
                int j;
                for (j = 0; j < info->count; j++) {
                    if (!func_020c66d8(i, heap, info->size)) {
                        return FALSE;
                    }
                }
            }
        }
    }
    return TRUE;
}

#pragma thumb reset
