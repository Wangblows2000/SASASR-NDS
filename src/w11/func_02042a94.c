#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 type : 8;
    u32 f8 : 4;
    u32 f12 : 4;
    u32 size : 16;
} UnkHdr_02042a94;

typedef struct {
    UnkHdr_02042a94 hdr;
    u32 a;
} UnkMsg_02042a94;

typedef struct {
    u32 mask[4];
    u32 count;
    u32 cur;
    u32 tick;
} UnkStruct_02042a94;

extern u32 data_027e018c;
u8 *func_02043154(u32 x);
u32 func_02041f94(u8 *p);
void func_020431f4(u32 a, void *m, s32 c, s32 d);

void func_02042a94(UnkStruct_02042a94 *o)
{
    UnkMsg_02042a94 msg;
    u32 i;
    u32 mask;
    if (o->count != 0) {
        if (++o->tick >= 4) {
            o->tick = 0;
            for (i = 0; i < 4; i++) {
                if (++o->cur == 4) {
                    o->cur = 0;
                }
                mask = o->mask[o->cur];
                if (mask != 0) {
                    break;
                }
            }
            if (mask != 0) {
                msg.hdr.type = 0x3f;
                msg.hdr.size = 8;
                msg.hdr.f8 = func_02041f94(func_02043154(data_027e018c));
                msg.hdr.f12 = 1 << o->cur;
                msg.a = o->mask[o->cur];
                func_020431f4(data_027e018c, &msg, 0, 0x32);
            }
        }
    }
}

#pragma thumb reset
