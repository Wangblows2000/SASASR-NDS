#include <nitro/types.h>
typedef struct {
    u8 pad0[0x358];
    u64 v;
} UnkStruct_02015430;
typedef struct { u32 a, b, c; } UnkStruct_02015430_t;
extern void *data_027e018c;
u64 func_02075388(UnkStruct_02015430 *p);
void func_020753c8(UnkStruct_02015430 *p, UnkStruct_02015430_t *t);
void *func_02043154(void *p);
void func_020417fc(void *p, UnkStruct_02015430_t *t);
void func_0201532c(u64 v, char *buf);

#pragma thumb on
void func_02015430(UnkStruct_02015430 *p) {
    UnkStruct_02015430_t t;
    char buf[16];
    u32 i;
    char *q;
    p->v = func_02075388(p);
    func_020753c8(p, &t);
    func_020417fc(func_02043154(data_027e018c), &t);
    q = buf;
    i = 16;
    do {
        *q++ = 0;
    } while (--i);
    func_0201532c(p->v, buf);
}
#pragma thumb reset
