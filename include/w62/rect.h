#ifndef W62_RECT_H
#define W62_RECT_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* 4x4 table of 8-byte rects at 0x020fdcc4; each u16 field is its own data_ symbol */
typedef struct {
    u16 v;
    u16 pad[3];
} W62RectField;

extern W62RectField data_020fdcc4[][4];
extern W62RectField data_020fdcc6[][4];
extern W62RectField data_020fdcc8[][4];
extern W62RectField data_020fdcca[][4];

void func_0207c9d0(s32 a, s32 b, s32 c, s32 d);
s32 func_0207f194(s32 a);

#ifdef __cplusplus
}
#endif
#endif
