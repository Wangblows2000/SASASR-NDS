#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x8148];
    u32 f8148;
    void *f814c;
    u32 f8150;
} UnkStruct_0205f1c0;

extern char data_0210a644[];

void func_02028d7c(const char *fmt, ...);
void func_0205e194(void *p);

static inline void Stop_0205f1c0(UnkStruct_0205f1c0 *p) {
    switch (p->f8148) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
        func_0205e194(p->f814c);
        p->f8148 = 0;
        p->f8150 = 0;
        break;
    }
}

void func_0205f1c0(UnkStruct_0205f1c0 *p, void *x) {
    func_02028d7c(data_0210a644);
    Stop_0205f1c0(p);
    p->f8148 = 1;
    p->f814c = x;
}

#pragma thumb reset
