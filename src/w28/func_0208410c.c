#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
} UnkObj_0212030c;

extern UnkObj_0212030c data_0212030c;
void func_0208897c(void);
void func_0207f15c(s32 *a, s32 *b);

void func_0208410c(void) {
    s32 v;
    func_0208897c();
    func_0207f15c(NULL, &v);
    if (v == 0) {
        data_0212030c.f4 = 0;
        data_0212030c.f0 = 0;
        data_0212030c.f2 = 0;
    }
}

#pragma thumb reset
