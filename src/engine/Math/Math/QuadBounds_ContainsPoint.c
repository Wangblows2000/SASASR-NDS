#include <nitro/types.h>

typedef struct { s32 x, y; } Pt_02037420;

#pragma thumb on
BOOL QuadBounds_ContainsPoint(s32 x, s32 y, Pt_02037420 *q)
{
    s32 minx = 256, maxx = 0, miny = 192, maxy = 0;
    if (q[0].x < minx) minx = q[0].x;
    if (minx > q[1].x) minx = q[1].x;
    if (minx > q[2].x) minx = q[2].x;
    if (minx > q[3].x) minx = q[3].x;
    if (q[0].x > maxx) maxx = q[0].x;
    if (maxx < q[1].x) maxx = q[1].x;
    if (maxx < q[2].x) maxx = q[2].x;
    if (maxx < q[3].x) maxx = q[3].x;
    if (q[0].y < miny) miny = q[0].y;
    if (miny > q[1].y) miny = q[1].y;
    if (miny > q[2].y) miny = q[2].y;
    if (miny > q[3].y) miny = q[3].y;
    if (q[0].y > maxy) maxy = q[0].y;
    if (maxy < q[1].y) maxy = q[1].y;
    if (maxy < q[2].y) maxy = q[2].y;
    if (maxy < q[3].y) maxy = q[3].y;
    if (x > minx && x < maxx && y > miny && y < maxy) {
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset
