#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x2c];
    u8 ok;
    u8 done;
} UnkStruct_02042bb4;

extern u8 data_02108134;
void func_02043208(void);
void func_02043228(void);
s32 func_0207576c(void *a, u32 tag, void (*f0)(void), void (*f1)(void));
void func_02042c80(UnkStruct_02042bb4 *p);

static inline void Try(UnkStruct_02042bb4 *p) {
    if (!p->done) {
        if (func_0207576c(&data_02108134, 0x43533350, func_02043208, func_02043228) == 3) {
            p->ok = 1;
        }
        p->done = 1;
    }
}

u8 func_02042bb4(UnkStruct_02042bb4 *p) {
    Try(p);
    if (!p->done) {
        Try(p);
        if (!p->done) {
            Try(p);
            if (!p->done) {
                Try(p);
                func_02042c80(p);
            }
        }
    }
    return p->ok;
}

#pragma thumb reset
