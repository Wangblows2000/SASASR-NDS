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
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void NetPacketQueue_Push(u8 *p, const void *m);
void NetManager_SendPacket(u32 a, void *m, s32 c, s32 d);

void NetSession_ReceivePacket(u8 *o, const void *m)
{
    UnkIn_02042374 in;
    UnkOut_02042374 out;
    UnkHdr_02042374 hdr;
    MI_CpuCopy8(m, &hdr, 4);
    switch (hdr.type) {
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3b:
    case 0x3c:
    case 0x3d:
    case 0x3e:
    case 0x3f:
        NetPacketQueue_Push(o + 0xdc, m);
        return;
    case 0x3a:
        MI_CpuCopy8(m, &in, 12);
        out.hdr.type = 0x3b;
        out.hdr.size = 0x10;
        out.hdr.f8 = o[0xd5];
        out.hdr.f12 = 1 << in.hdr.f8;
        out.a = in.a;
        out.b = in.b;
        out.frame = *(vu32 *)0x02fffc3c;
        NetManager_SendPacket(data_027e018c, &out, 0, 5);
        break;
    }
}

#pragma thumb reset
