#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 len;
    u16 text[1];
} UnkName_020812f8;

typedef struct {
    u8 f0;
    u8 f1;
} UnkStruct_021202e4;

extern UnkStruct_021202e4 data_021202e4;
UnkName_020812f8 *func_0207f3a0(void);
void *func_0208cf4c(s32 a, s32 b);
void func_0208137c(void);
void func_020d5040(u16 v, void *dst, u32 size);
void func_020d5058(const void *src, void *dst, u32 size);
void func_0208d204(void *w, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, u16 *text);
void func_0208d2e4(void *w);
void func_0207f384(void (*cb)(void));
void func_02089e50(s32 a, s32 b, s32 c, s32 d, s32 e);
void func_0207f11c(void (*cb)(void));
void func_02081574(void);
void func_020813cc(void);

void func_020812f8(void) {
    u16 buf[11];
    UnkName_020812f8 *name = func_0207f3a0();
    void *win = func_0208cf4c(0, 0);
    data_021202e4.f1 = 0;
    data_021202e4.f0 = 0;
    func_0208137c();
    func_020d5040(0, buf, sizeof(buf));
    func_020d5058(name->text, buf, name->len * 2);
    func_0208d204(win, 8, 0x35, 0xf0, 0x1c, 2, 0x480, buf);
    func_0208d2e4(win);
    func_0207f384(func_02081574);
    func_02089e50(0x1d, 4, 0, -1, 0);
    func_0207f11c(func_020813cc);
}

#pragma thumb reset
