#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
} UnkStruct_0208ac04;

extern UnkStruct_0208ac04 *data_0212037c;
extern int func_020d83fc(void);
extern void func_020d8410(int e);
extern void func_020d5208(const void *src, void *dst, u32 size);

int func_0208ac04(int aid) {
    UnkStruct_0208ac04 st;
    int e;
    u16 bit;
    e = func_020d83fc();
    bit = 1 << aid;
    if (!(data_0212037c->f2 & bit)) {
        func_020d8410(e);
        return 0;
    }
    func_020d5208(data_0212037c, &st, 0xe);
    func_020d8410(e);
    if (st.f4 & bit) return 2;
    if (st.f6 & bit) return 3;
    if (st.f8 & bit) return 4;
    if (st.fa & bit) return 5;
    if (st.fc & bit) return 6;
    return 1;
}

#pragma thumb reset
