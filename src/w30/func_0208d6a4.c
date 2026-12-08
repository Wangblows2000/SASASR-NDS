#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    void *f4;
} UnkStruct_021203a8;

typedef struct {
    u32 a;
    u32 b;
} UnkBuf_0208d6a4;

extern UnkStruct_021203a8 data_021203a8;
extern void *func_0208d638(u32 size, s32 align);
extern BOOL func_020d9ce4(UnkBuf_0208d6a4 *b);
extern void func_020d86f4(void);
extern void func_020d9d60(UnkBuf_0208d6a4 *b);
extern void func_020d9e90(s32 a, s32 b, void *p, s32 c);
extern void func_020da1dc(s32 a);
extern BOOL func_020da208(s32 a);
extern void func_0208d71c(void);

void func_0208d6a4(void) {
    UnkBuf_0208d6a4 buf;
    data_021203a8.f4 = func_0208d638(0x3a, 4);
    if (!func_020d9ce4(&buf)) {
        func_020d86f4();
    }
    func_020d9d60(&buf);
    func_020d9e90(0, 4, data_021203a8.f4, 5);
    func_020da1dc(2);
    if (func_020da208(2)) {
        func_020d86f4();
    }
    func_0208d71c();
}

#pragma thumb reset
