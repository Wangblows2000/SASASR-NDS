#include <nitro/types.h>
#include "w36/gs.h"

#pragma thumb on

typedef struct {
    char c[0x10];
} Key_020ac85c;

extern const Key_020ac85c data_020fdfd4;
extern char data_021115d8[];
extern char *data_021115a0;

void func_020ac384(char *buf, s32 len);
void func_0209ae30(void *q);

void func_020ac85c(void) {
    s32 i;
    if (data_02121050.list != 0) {
        for (i = func_0209ae5c(data_02121050.list) - 1; i >= 0; i--) {
            Key_020ac85c k = data_020fdfd4;
            {
                Key_020ac85c t = k;
                data_021115a0 = data_021115d8;
                func_020ac384(t.c, 0xf);
                func_020ac7c8(i, 0, 0, t.c, 0);
            }
        }
        func_0209ae30(data_02121050.list);
        data_02121050.list = 0;
    }
}

#pragma thumb reset
