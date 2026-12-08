#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 fileId : 24;
    u32 flags : 8;
} UnkBankInfo_020c7b44;

UnkBankInfo_020c7b44 *func_020c75dc(int idx);
void *func_020c7cd0(u32 fileId, void *heap, u32 b);
void *func_020c7c8c(u32 fileId, void *heap, u32 b);
void *func_020c7804(u32 fileId);

int func_020c7b44(int idx, u32 flags, void *heap, u32 b, void **out) {
    UnkBankInfo_020c7b44 *info = func_020c75dc(idx);
    void *data;
    if (info == NULL) {
        return 5;
    }
    if (flags & 4) {
        if (info->flags & 1) {
            data = func_020c7cd0(info->fileId, heap, b);
        } else {
            data = func_020c7c8c(info->fileId, heap, b);
        }
        if (data == NULL) {
            return 9;
        }
    } else {
        data = func_020c7804(info->fileId);
    }
    if (out != NULL) {
        *out = data;
    }
    return 0;
}

#pragma thumb reset
