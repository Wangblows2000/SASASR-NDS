#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 fileId;
    u16 bank;
} UnkSeqInfo_020c7a1c;

UnkSeqInfo_020c7a1c *func_020c74f8(int idx);
int func_020c7a6c(u32 bank, u32 flags, void *heap, u32 b, u32 c);
void *func_020c7c04(u32 fileId, void *heap, u32 b);
void *func_020c7804(u32 fileId);

int func_020c7a1c(int idx, u32 flags, void *heap, u32 b, void **out) {
    UnkSeqInfo_020c7a1c *info = func_020c74f8(idx);
    int ret;
    void *data;
    if (info == NULL) {
        return 2;
    }
    ret = func_020c7a6c(info->bank, flags, heap, b, 0);
    if (ret != 0) {
        return ret;
    }
    if (flags & 1) {
        data = func_020c7c04(info->fileId, heap, b);
        if (data == NULL) {
            return 6;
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
