#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 language;
    u8 pad[0x53];
} UnkInfo_02043180;

void *func_02043668(void *heap, u32 size, s32 tag);
void func_020436c4(void *heap, void *p);
void func_020d8578(UnkInfo_02043180 *info);
void func_0207ed34(void *p, s32 lang, s32 c);

void func_02043180(void **o)
{
    UnkInfo_02043180 info;
    s32 lang;
    void *p = func_02043668(o[0], 0x40000, 0x48);
    if (p != NULL) {
        func_020d8578(&info);
        switch (info.language) {
        case 1:
            lang = 1;
            break;
        case 2:
            lang = 2;
            break;
        case 4:
            lang = 4;
            break;
        case 3:
            lang = 3;
            break;
        case 5:
            lang = 5;
            break;
        default:
            lang = 1;
            break;
        }
        func_0207ed34(p, lang, 0);
        func_020436c4(o[0], p);
    }
}

#pragma thumb reset
