#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} UnkRect_0208db08;

typedef struct {
    u16 left;
    u16 top;
    u16 right;
    u16 bottom;
} UnkBox_0208db08;

extern BOOL DWCUtilInput_IsTouchPressed(UnkBox_0208db08 *b);

BOOL DWCUtilInput_IsTouchPressedPosSize(const UnkRect_0208db08 *r) {
    UnkBox_0208db08 b;
    if ((*(vu16 *)0x02ffffa8 & 0x8000) >> 15) {
        return FALSE;
    }
    b.left = r->x;
    b.top = r->y;
    b.right = r->x + r->w;
    b.bottom = r->y + r->h;
    return DWCUtilInput_IsTouchPressed(&b);
}

#pragma thumb reset
