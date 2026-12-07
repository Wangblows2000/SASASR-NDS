#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 type : 8;
    u32 f8 : 4;
    u32 f12 : 4;
    u32 size : 16;
} UnkHdr_02042374;

typedef struct {
    UnkHdr_02042374 hdr;
    u32 a;
    u32 b;
} UnkIn_02042374;

typedef struct {
    UnkHdr_02042374 hdr;
    u32 a;
    u32 b;
    u32 frame;
} UnkOut_02042374;

extern u32 data_027e018c;
void func_020d5208(const void *src, void *dst, u32 n);
void func_0204130c(u8 *p, const void *m);
void func_020431f4(u32 a, void *m, s32 c, s32 d);

void func_02042374(u8 *o, const void *m)
{
    UnkIn_02042374 in;
    UnkOut_02042374 out;
    UnkHdr_02042374 hdr;
    func_020d5208(m, &hdr, 4);
    switch (hdr.type) {
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3b:
    case 0x3c:
    case 0x3d:
    case 0x3e:
    case 0x3f:
        func_0204130c(o + 0xdc, m);
        return;
    case 0x3a:
        func_020d5208(m, &in, 12);
        out.hdr.type = 0x3b;
        out.hdr.size = 0x10;
        out.hdr.f8 = o[0xd5];
        out.hdr.f12 = 1 << in.hdr.f8;
        out.a = in.a;
        out.b = in.b;
        out.frame = *(vu32 *)0x02fffc3c;
        func_020431f4(data_027e018c, &out, 0, 5);
        break;
    }
}

#pragma thumb reset
