#include <nitro/types.h>

typedef struct {
    u8 pad[0x1c];
    void (*free)(void *p);
    u8 pad2[8];
    s32 f28;
} UnkStruct_021136cc;

typedef struct {
    u8 pad[0x1c];
    void *buf;
} UnkStruct_02121be0;

extern UnkStruct_021136cc *data_021136cc;
extern UnkStruct_02121be0 data_02121be0;
extern void *data_02121bd4;
extern void *data_02121e28;
s32 func_020b851c(void);
void func_020d6ec8(u32 ms);
s32 func_020b6f6c(void);
void func_020b8490(void);
void func_020b8788(void);

#pragma thumb on

s32 func_020b8428(void) {
    s32 r;

    if (data_02121bd4 == NULL) {
        data_02121bd4 = data_02121e28;
    }
    r = func_020b851c();
    while (r == -26) {
        func_020d6ec8(100);
        r = func_020b851c();
    }
    r = func_020b6f6c();
    if (r >= 0) {
        func_020b8490();
        if (data_021136cc->f28 == 0) {
            data_021136cc->free(data_02121be0.buf);
        }
        data_021136cc = NULL;
        func_020b8788();
    }
    return r;
}

#pragma thumb reset
