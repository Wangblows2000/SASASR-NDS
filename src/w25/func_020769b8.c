// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 len;
    char name[0x20];
    u32 f24;
    u32 len2;
    char name2[0xe];
} UnkStruct_020769b8;

extern char data_0210d4d0[];
extern char data_0210d4dc[];

u32 func_02077cf8(const char *s);
void func_02077bc4(void *dst, const void *src, u32 n);

s32 func_020769b8(UnkStruct_020769b8 *s) {
    s->len = func_02077cf8(data_0210d4d0);
    func_02077bc4(s->name, data_0210d4d0, s->len);
    s->f24 = 1;
    s->len2 = func_02077cf8(data_0210d4dc);
    if (s->len2 > 0xd) {
        return -1;
    }
    func_02077bc4(s->name2, data_0210d4dc, s->len2);
    return 0;
}

#pragma thumb reset
