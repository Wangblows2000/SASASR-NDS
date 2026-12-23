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

u32 AOSS_StrLen(const char *s);
void AOSS_MemCpy(void *dst, const void *src, u32 n);

s32 AOSS_InitApConfig(UnkStruct_020769b8 *s) {
    s->len = AOSS_StrLen(data_0210d4d0);
    AOSS_MemCpy(s->name, data_0210d4d0, s->len);
    s->f24 = 1;
    s->len2 = AOSS_StrLen(data_0210d4dc);
    if (s->len2 > 0xd) {
        return -1;
    }
    AOSS_MemCpy(s->name2, data_0210d4dc, s->len2);
    return 0;
}

#pragma thumb reset
