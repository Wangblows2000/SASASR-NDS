// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    void (*fc)(u32 arg);
} UnkStruct_0211eb40;

extern UnkStruct_0211eb40 data_0211eb40;
extern u8 data_0211eb60[];

BOOL func_02078838(void);
BOOL func_020d7188(void *mq, void *msg, s32 flags);
u32 func_020d83fc(void);
void func_020d8410(u32 e);

s32 func_02077f3c(void) {
    s32 more = 1;
    s32 ret = -1;
    u32 msg;
    u32 e;
    if (data_0211eb40.fc == NULL) {
        return ret;
    }
    if (func_02078838() == 0) {
        return -1;
    }
    do {
        func_020d7188(data_0211eb60, &msg, 1);
        switch (msg) {
        case 4:
        case 5:
            break;
        case 20:
            more = 0;
            ret = 0;
            data_0211eb40.fc(data_0211eb40.f8);
            break;
        case 0: case 1: case 2: case 3:
        case 6: case 7: case 8: case 9: case 10: case 11: case 12:
        case 13: case 14: case 15: case 16: case 17: case 18: case 19:
        default:
            more = 0;
            break;
        }
    } while (more != 0);
    e = func_020d83fc();
    data_0211eb40.f0 = 0;
    data_0211eb40.fc = NULL;
    func_020d8410(e);
    return ret;
}

#pragma thumb reset
