#include <nitro/types.h>
extern void *shape_g2d_CharCanvas[][4];
#pragma thumb on
void *OBJSizeToShape(u8 *p) {
    return shape_g2d_CharCanvas[p[1]][p[0]];
}
#pragma thumb reset
