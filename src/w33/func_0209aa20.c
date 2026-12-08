#include <nitro/types.h>
#include <w33/trans.h>

#pragma thumb on

u8 func_02091a40(void *p);
void func_02075758(s32 kind, s32 code);
u8 func_0209a81c(u8 aid);
u16 func_0209a424(const void *buf);
void func_0209ac04(u8 aid, const void *buf, s32 size);
void func_0209ac7c(u8 aid, const void *buf, s32 size);
void func_0209ad10(u8 aid, const void *buf, s32 size);

void func_0209aa20(void *p, const void *buf, s32 size) {
    u8 aid = func_02091a40(p);
    u16 type;
    if (aid == 0xff) {
        func_02075758(6, -0x17d68);
        return;
    }
    switch (func_0209a81c(aid)) {
    case 0:
        type = func_0209a424(buf);
        if (type >= 2 && type < 5) {
            func_0209ac04(aid, buf, size);
        }
        break;
    case 1:
        func_0209ac04(aid, buf, size);
        break;
    case 2:
        func_0209ac7c(aid, buf, size);
        break;
    case 3:
        func_0209ad10(aid, buf, size);
        break;
    case 4:
        data_02120d5c->conn[aid].unk1D = 1;
        data_02120d5c->conn[aid].unk10 = 0;
        data_02120d5c->conn[aid].unk18 = 0;
        break;
    default:
        func_02075758(6, -0x17d4a);
        break;
    }
}

#pragma thumb reset
