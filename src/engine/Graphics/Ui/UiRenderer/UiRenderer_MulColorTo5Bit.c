// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
#include <nitro/types.h>
s32 UiRenderer_MulColorTo5Bit(s32 a, s32 b) {
    s32 x = (a << 12) / 255;
    s32 y = (b << 12) / 255;
    s32 m = (s32)(((s64)x * y + 0x800) >> 12);
    return (((m * 255) >> 12) * 31) / 255;
}
