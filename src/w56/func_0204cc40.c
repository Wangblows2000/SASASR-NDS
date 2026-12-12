#include <nitro/types.h>

typedef struct {
    u32 key;
    s32 val;
} UnkArgs_0204cc40;

typedef struct {
    u8 pad0[0xc];
    UnkArgs_0204cc40 *args;
} UnkReq_0204cc40;

extern u8 *data_027e0064;

#define W56_S32(o) (*(s32 *)(data_027e0064 + (o)))
#define W56_U8(o) (*(u8 *)(data_027e0064 + (o)))

#pragma thumb on
void func_0204cc40(void *self, UnkReq_0204cc40 *req) {
    UnkArgs_0204cc40 *a = req->args;
    switch (a->key) {
    case 0x33c79630:
        if (a->val <= 0x11) {
            W56_S32(0xb08) = a->val;
        }
        break;
    case 0x3889e78d:
        if (a->val < 0xb) {
            W56_S32(0xb88) = a->val;
        }
        break;
    case 0x718d6b7b:
        if (a->val <= 3) {
            W56_S32(0xb8c) = a->val;
        }
        break;
    case 0x84dd774d:
        W56_S32(0xb10) = a->val;
        break;
    case 0x0b2783c6:
        W56_S32(0xb0c) = a->val;
        break;
    case 0x1d662126:
        W56_U8(0xbcd) = a->val != 0;
        break;
    case 0xc196bd30:
        W56_U8(0xbcf) = a->val != 0;
        break;
    case 0xe095fdd9:
        W56_U8(0xae4) = a->val;
        break;
    case 0x28c185dc:
        W56_S32(0xb98) = a->val;
        break;
    case 0x2ab90129:
        W56_U8(0xbd0) = a->val != 0;
        break;
    case 0x4ecf88cf:
        W56_S32(0xb1c) = a->val;
        break;
    case 0x9318dd41:
        W56_S32(0xb18) = a->val;
        break;
    case 0x7c34e3dc:
        W56_S32(0xb14) = a->val;
        break;
    }
}
#pragma thumb reset
