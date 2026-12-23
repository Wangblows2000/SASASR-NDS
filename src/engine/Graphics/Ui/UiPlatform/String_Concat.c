// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
#include <nitro/types.h>

#pragma thumb on
void String_Concat(char *dst, const char *a, const char *b) {
    while (*a != 0) {
        *dst++ = *a++;
    }
    while (*b != 0) {
        *dst++ = *b++;
    }
    *dst = 0;
}
#pragma thumb reset
