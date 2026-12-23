#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *buf;
    u32 len;
    u32 x;
} UnkStruct_02048634_req;

typedef struct {
    u8 pad0[8];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 rest : 27;
    u8 padc[0x20 - 0xc];
    void (*fn20)(u32, u32, UnkStruct_02048634_req *);
    u32 unk24;
    u8 pad28[0x3c - 0x28];
    u32 unk3c;
    u8 data40[0x474 - 0x40];
    u16 unk474;
    u16 unk476;
    u8 pad478[0x5c8 - 0x478];
    u16 unk5c8;
} UnkStruct_02048634_s;

typedef struct {
    u8 pad0[0x20];
    UnkStruct_02048634_s *s;
} UnkStruct_02048634;

u32 WM_SetMPDataToPortEx(void (*)(UnkStruct_02048634 *), UnkStruct_02048634_s *, void *, u16, u16, u16, u32);

void WFSi_SendCallback(UnkStruct_02048634 *a) {
    UnkStruct_02048634_s *s = a->s;
    UnkStruct_02048634_req req;
    if (s->b1) {
        s->b4 = 0;
        if (s->b1 && s->b3 && !s->b4) {
            req.buf = s->data40;
            req.x = s->unk5c8 == 0 ? 0xfffe : 1;
            req.len = s->unk5c8 == 0 ? s->unk474 : s->unk476;
            s->fn20(s->unk24, 4, &req);
            if ((s32)req.len > 0) {
                s->b4 = WM_SetMPDataToPortEx(WFSi_SendCallback, s, req.buf, *(volatile u32 *)&req.len, req.x, s->unk3c, 3) == 2;
            }
        }
    }
}

#pragma thumb reset
