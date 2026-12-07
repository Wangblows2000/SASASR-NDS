#include <w12/wl.h>

#pragma thumb on

typedef struct {
    UnkStruct_wl b;
    u8 pad[0x31a8 - sizeof(UnkStruct_wl)];
    u32 unk31a8;
} UnkStruct_wlmain;

typedef struct {
    u16 unk0;
    u16 code;
} UnkStruct_wlmsg;

extern UnkStruct_wlmain *data_02117844;
void func_02041254(u32);
void func_02040444(u32, u32);
void func_020435e4(UnkStruct_wlmain *);
void func_020465d8(void);
void func_020de624(void (*)(void));

static inline BOOL check_mode2(void) {
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

void func_02045d74(UnkStruct_wlmsg *msg) {
    UnkStruct_wlmain *g = data_02117844;
    u16 code = msg->code;
    if (g->unk31a8 == 0) {
        switch (code) {
        case 0:
        case 2:
        case 5:
        case 7:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            if (check_mode2()) {
                func_02041254(0);
            }
            func_02040444(g->b.unkc, 0xf);
            g->unk31a8 = code;
            break;
        }
    }
    func_020435e4(g);
    func_020de624(func_020465d8);
}

#pragma thumb reset
