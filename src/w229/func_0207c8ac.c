#include <nitro/types.h>

#pragma thumb on

typedef struct { u16 x0; u16 x2; } UnkStruct_020fd4d4;
extern const UnkStruct_020fd4d4 data_020fd4d4[];
extern const UnkStruct_020fd4d4 data_020fd4d6[];
extern void *data_021202b8;
void *func_0208cf4c(int a, int b);
void *func_0207f268(void *a, void *b);
void *func_0207c928(void);
void func_0208d204(void *w, int x, int y, int wd, int ht, int pal, void *font, void *text);
int func_0207f178(void);
void func_0208d0f8(void *w, int a, int b, int c, int d, const void *e);
void func_0208d2e4(void *w);

void func_0207c8ac(const void *a, void *b) {
    void *w = func_0208cf4c(0, 0);
    void *text = func_0207f268(data_021202b8, b);
    func_0208d204(w, 0xd, 0x3c, 0xe6, 0x5e, 2, func_0207c928(), text);
    {
        int i = func_0207f178();
        int j = func_0207f178();
        func_0208d0f8(w, data_020fd4d4[i].x0, data_020fd4d6[j].x0, 2, 0x209, a);
    }
    func_0208d2e4(w);
}

#pragma thumb reset
