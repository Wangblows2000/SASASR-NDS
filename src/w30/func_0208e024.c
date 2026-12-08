#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x19c];
    void *queue;    /* 0x19c */
} UnkStruct_021203cc;

extern UnkStruct_021203cc *data_021203cc;
extern void func_0208dccc(void *o);
extern void func_0208cb60(void *q, void *p);

void func_0208e024(void *o) {
    s32 idx = 0;
    func_0208dccc(o);
    if ((u8 *)o >= (u8 *)&data_021203cc[1]) {
        idx = 1;
    }
    func_0208cb60(data_021203cc[idx].queue, o);
}

#pragma thumb reset
