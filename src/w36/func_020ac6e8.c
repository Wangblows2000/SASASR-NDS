#include <nitro/types.h>

#pragma thumb on

extern char data_021116b4[];
extern char data_021116c0[];
extern char data_021116cc[];
extern char data_021116d8[];

s32 func_020e392c(const void *a, const void *b, u32 n);
void func_020ac508(char *s, s32 len);
void func_020ac578(char *s, s32 len);
void func_020ac5dc(char *s, s32 len);
void func_020ac67c(char *s, s32 len);

void func_020ac6e8(char *s, s32 len) {
    s[len] = 0;
    if (func_020e392c(s, data_021116b4, 8) == 0) {
        func_020ac508(s, len);
    } else if (func_020e392c(s, data_021116c0, 9) == 0) {
        func_020ac578(s, len);
    } else if (func_020e392c(s, data_021116c0, 9) == 0) {
        func_020ac578(s, len);
    } else if (func_020e392c(s, data_021116cc, 8) == 0) {
        func_020ac5dc(s, len);
    } else if (func_020e392c(s, data_021116d8, 8) == 0) {
        func_020ac67c(s, len);
    }
}

#pragma thumb reset
