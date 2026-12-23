// bss: 0x02120374-0x02120378
#include <nitro/types.h>
#include "base.h"

typedef struct UnkStruct_02120374 UnkStruct_02120374;

struct UnkStruct_02120374 {
    u8 f0[0x13b8];
    u16 f13b8;
    u8 f13ba[0x1b90 - 0x13ba];
    u32 f1b90;
    volatile u8 f1b94;
    u8 f1b95;
    u8 f1b96;
};

#define sWork_util_usb_search data_02120374_ext

#undef sWork_util_usb_search

#pragma thumb on

UnkStruct_02120374 *sWork_util_usb_search = 0;
void WM_ReadStatus(u16 *p);
s32 WM_Reset(void (*cb)(void *));
s32 WM_End(void (*cb)(void *));
void DWCUtilUsbSearch_WmCallback(void *msg);
void DWCUtilTask_Delete(s32 a, u32 b);
void DWCUtilHeap_FreeAndClear(void **p);

BOOL DWCUtilUsbSearch_Stop(void) {
    sWork_util_usb_search->f1b94 = 1;
    WM_ReadStatus(&sWork_util_usb_search->f13b8);
    if (sWork_util_usb_search->f13b8 != 2) {
        if (WM_Reset(DWCUtilUsbSearch_WmCallback) != 2) {
            return FALSE;
        }
        do {
            WM_ReadStatus(&sWork_util_usb_search->f13b8);
        } while (sWork_util_usb_search->f13b8 != 2);
    }
    if (WM_End(DWCUtilUsbSearch_WmCallback) != 2) {
        return FALSE;
    }
    if (sWork_util_usb_search->f1b90 != 0) {
        DWCUtilTask_Delete(0, sWork_util_usb_search->f1b90);
    }
    while (sWork_util_usb_search->f1b94 != 2) {
    }
    DWCUtilHeap_FreeAndClear((void **)&sWork_util_usb_search);
    return TRUE;
}

#pragma thumb reset
