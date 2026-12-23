// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 b[5]; } UnkStruct_0207a010_K5;
typedef struct { u8 b[13]; } UnkStruct_0207a010_K13;
typedef struct { u8 b[16]; } UnkStruct_0207a010_K16;
typedef struct { u32 w[16]; } UnkStruct_0207a010_Blk;

typedef struct {
    u32 f0;
    u32 f4;
} UnkStruct_0211f070;

typedef struct {
    u8 pad0[0xc];
    u32 fc;
    u32 f10;
} UnkStruct_0211ee70;

extern char sRakuRakuSettings[];
extern char data_0211f044[];
extern UnkStruct_0211f070 data_0211f070;
extern UnkStruct_0211ee70 data_0211ee70;
extern u8 data_0211f0a8[];
extern u8 data_0211ee84[];
extern UnkStruct_0207a010_Blk data_0211ef04;
extern UnkStruct_0207a010_Blk data_0211f140;

char *strcpy(char *dst, const char *src);
void memcpy(void *dst, const void *src, u32 n);
u32 strlen(const char *s);
void RakuRaku_HexToBytes(u8 *dst, const char *src, u32 n);

s32 RakuRaku_ExportSettings(void) {
    s32 ret = 1;
    char buf[0x21];
    s32 k;
    u8 *src;
    u8 *key;
    u8 *dst;

    strcpy(sRakuRakuSettings, data_0211f044);
    switch (data_0211f070.f0) {
    case 0:
        data_0211ee70.fc = 0;
        break;
    case 1:
        if (data_0211f070.f4 == 0) {
            ret = -7;
            break;
        }
        data_0211ee70.f10 = data_0211f070.f4;
        src = data_0211f0a8;
        dst = data_0211ee84;
        for (k = 0; k < 4; k++) {
            key = (u8 *)buf;
            memcpy(buf, src, 0x20);
            buf[0x20] = 0;
            switch (strlen(buf)) {
            case 5:
                data_0211ee70.fc = 1;
                *(UnkStruct_0207a010_K5 *)dst = *(UnkStruct_0207a010_K5 *)key;
                break;
            case 10:
                data_0211ee70.fc = 1;
                RakuRaku_HexToBytes(dst, (char *)key, 10);
                break;
            case 13:
                data_0211ee70.fc = 2;
                *(UnkStruct_0207a010_K13 *)dst = *(UnkStruct_0207a010_K13 *)key;
                break;
            case 26:
                data_0211ee70.fc = 2;
                RakuRaku_HexToBytes(dst, (char *)key, 26);
                break;
            case 16:
                data_0211ee70.fc = 3;
                *(UnkStruct_0207a010_K16 *)dst = *(UnkStruct_0207a010_K16 *)key;
                break;
            case 32:
                data_0211ee70.fc = 3;
                RakuRaku_HexToBytes(dst, (char *)key, 32);
                break;
            case 0:
                break;
            default:
                ret = -7;
                break;
            }
            src += 0x28;
            dst += 0x20;
        }
        break;
    case 2:
        data_0211ee70.fc = 4;
        __memcpy(&data_0211ef04, &data_0211f140, sizeof(data_0211ef04));
        break;
    case 3:
        data_0211ee70.fc = 5;
        __memcpy(&data_0211ef04, &data_0211f140, sizeof(data_0211ef04));
        break;
    default:
        ret = -7;
        break;
    }
    return ret;
}

#pragma thumb reset
