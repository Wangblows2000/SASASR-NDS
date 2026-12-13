#include <nitro/types.h>
#include "w15/arg.h"
#include "w15/var.h"

#pragma thumb on

typedef struct { u8 name[10]; u8 pad[14]; } UnkElem_02052d44;
typedef struct { u8 pad[0x10]; UnkElem_02052d44 arr[1]; } UnkStruct_02052d44;
extern UnkStruct_02052d44 *data_027e0064;
typedef struct { u32 v; } H2d44;
typedef struct { H2d44 h; s32 type; } V2d44;
s32 func_0206c9d4(u8 *s, s32 n);
void func_0206c1e8(H2d44 h, s32 b);

void func_02052d44(s32 p0, UnkStruct_w15arg *p1) {
    u8 i;
    u8 *src = data_027e0064->arr[(u8)p1->val[0]].name;
    u8 buf[11] = {0};
    V2d44 t;
    s32 a;
    for (i = 0; i < 10; i++) {
        buf[i] = src[i];
    }
    buf[10] = 0;
    a = func_0206c9d4(buf, 11) + 2;
    t.h.v = a;
    t.type = 5;
    func_0206c1e8(t.h, 5);
    func_0206c61c(p1->f14, (UnkVar_w15 *)&t);
    func_0206c784((UnkVar_w15 *)&t);
}

#pragma thumb reset
