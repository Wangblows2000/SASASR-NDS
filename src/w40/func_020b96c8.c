#include <nitro/types.h>

typedef struct {
    u8 pad[0x50];
    u32 myAddr;
} UnkStruct_02121dd8;

typedef struct {
    u32 ip;
    u8 mac[6];
    u16 time;
} UnkStruct_ArpEntry;

typedef struct {
    u16 time;
    u8 pad[10];
} UnkStruct_ArpTime;

extern UnkStruct_02121dd8 data_02121dd8;
extern u8 data_02121e40[6];
extern u8 data_02113735[6];
extern UnkStruct_ArpEntry data_02121ef0[8];
extern UnkStruct_ArpTime data_02121efa[8];
u32 func_020d83fc(void);
void func_020d8410(u32 e);
BOOL func_020b93f8(u32 addr);
BOOL func_020b9420(u32 addr);
u64 func_020d7dd8(void);

#pragma thumb on

u8 *func_020b96c8(u32 ip) {
    u32 e = func_020d83fc();
    u8 *mac = NULL;
    u32 i;

    if (ip == 0x7f000001 || ip == data_02121dd8.myAddr) {
        mac = data_02121e40;
    } else if (func_020b93f8(ip) || func_020b9420(ip)) {
        mac = data_02113735;
    } else {
        for (i = 0; i < 8; i++) {
            if (ip == data_02121ef0[i].ip) {
                data_02121efa[i].time = (u16)(func_020d7dd8() >> 16);
                mac = data_02121ef0[i].mac;
                break;
            }
        }
    }
    func_020d8410(e);
    return mac;
}

#pragma thumb reset
