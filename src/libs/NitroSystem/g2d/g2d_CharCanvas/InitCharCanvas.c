#include <nitro/types.h>
typedef struct { s32 a; s32 b; s32 c; u8 d; s32 f; s32 e; } UnkStruct_020c5000;
#pragma thumb on
void InitCharCanvas(UnkStruct_020c5000 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    p->b = b;
    p->c = c;
    p->d = d;
    p->a = a;
    p->e = e;
    p->f = f;
}
#pragma thumb reset
