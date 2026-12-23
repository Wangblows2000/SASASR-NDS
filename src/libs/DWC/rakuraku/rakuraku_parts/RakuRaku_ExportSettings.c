// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"

typedef struct UnkStruct_0207a010_K13 UnkStruct_0207a010_K13;
typedef struct UnkStruct_0207a010_K16 UnkStruct_0207a010_K16;
typedef struct UnkStruct_0207a010_K5 UnkStruct_0207a010_K5;

struct UnkStruct_0207a010_K5 { u8 b[5]; };

struct UnkStruct_0207a010_K13 { u8 b[13]; };

struct UnkStruct_0207a010_K16 { u8 b[16]; };

#pragma thumb on

s32 RakuRaku_ExportSettings(void) {
    s32 ret = 1;
    char buf[0x21];
    s32 k;
    u8 *src;
    u8 *key;
    u8 *dst;

    strcpy(((char *)&sRakuRakuSettings), ((char *)&data_0211f044));
    switch (data_0211f070.f0) {
    case 0:
        data_0211ee70.deadline = 0;
        break;
    case 1:
        if (data_0211f070.f4 == 0) {
            ret = -7;
            break;
        }
        data_0211ee70.maxAccessPoints = data_0211f070.f4;
        src = data_0211f0a8;
        dst = data_0211ee84;
        for (k = 0; k < 4; k++) {
            key = (u8 *)buf;
            memcpy(buf, src, 0x20);
            buf[0x20] = 0;
            switch (strlen(buf)) {
            case 5:
                data_0211ee70.deadline = 1;
                *(UnkStruct_0207a010_K5 *)dst = *(UnkStruct_0207a010_K5 *)key;
                break;
            case 10:
                data_0211ee70.deadline = 1;
                RakuRaku_HexToBytes(dst, (char *)key, 10);
                break;
            case 13:
                data_0211ee70.deadline = 2;
                *(UnkStruct_0207a010_K13 *)dst = *(UnkStruct_0207a010_K13 *)key;
                break;
            case 26:
                data_0211ee70.deadline = 2;
                RakuRaku_HexToBytes(dst, (char *)key, 26);
                break;
            case 16:
                data_0211ee70.deadline = 3;
                *(UnkStruct_0207a010_K16 *)dst = *(UnkStruct_0207a010_K16 *)key;
                break;
            case 32:
                data_0211ee70.deadline = 3;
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
        data_0211ee70.deadline = 4;
        __memcpy(&data_0211ef04, &data_0211f140, sizeof(data_0211ef04));
        break;
    case 3:
        data_0211ee70.deadline = 5;
        __memcpy(&data_0211ef04, &data_0211f140, sizeof(data_0211ef04));
        break;
    default:
        ret = -7;
        break;
    }
    return ret;
}

#pragma thumb reset
