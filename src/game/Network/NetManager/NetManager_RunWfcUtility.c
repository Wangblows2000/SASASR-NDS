#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 language;
    u8 pad[0x53];
} UnkInfo_02043180;

void *NetHeap_Alloc(void *heap, u32 size, s32 tag);
void NetHeap_Free(void *heap, void *p);
void OS_GetOwnerInfo(UnkInfo_02043180 *info);
void DWC_StartUtility(void *p, s32 lang, s32 c);

void NetManager_RunWfcUtility(void **o)
{
    UnkInfo_02043180 info;
    s32 lang;
    void *p = NetHeap_Alloc(o[0], 0x40000, 0x48);
    if (p != NULL) {
        OS_GetOwnerInfo(&info);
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
        DWC_StartUtility(p, lang, 0);
        NetHeap_Free(o[0], p);
    }
}

#pragma thumb reset
