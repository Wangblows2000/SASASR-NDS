#include <nitro/types.h>

typedef struct {
    u8 pad[0x18];
    void *(*alloc)(u32 size);
    void (*free)(void *p);
} UnkStruct_021136cc;

extern UnkStruct_021136cc *data_021136cc;
extern u8 data_02121c14[];
extern void *data_02121c10;
void func_020d7118(void *list, void *buf, s32 n);
void func_020b6fd8(void *p);

#pragma thumb on

s32 func_020b6f10(s32 n) {
    u32 tabSize = (n * 4 + 3) & ~3;
    u32 elemSize = (n * 0x2c + 3) & ~3;
    u8 *buf;
    u8 *p;

    buf = data_021136cc->alloc(elemSize + tabSize);
    if (buf == NULL) {
        return -1;
    }
    func_020d7118(data_02121c14, buf, n);
    p = buf + tabSize;
    while (n > 0) {
        func_020b6fd8(p);
        n--;
        p += 0x2c;
    }
    data_02121c10 = buf;
    return 0;
}

#pragma thumb reset
