#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *buf;
    u32 f4;
    u16 f8;
    u8 fa[0xa];
    u8 f14[8];
    u8 f1c;
    u8 f1d;
    u8 f1e[2];
    u8 f20[0x24];
} UnkCfg_02089994;

typedef struct {
    u8 pad0[0xf00];
    u8 ff00[0x470];
    void (*cb)(s32 a);       /* 0x1370 */
    UnkCfg_02089994 cfg;     /* 0x1374 */
    u16 f13b8;
    u8 pad13ba[0x1b88 - 0x13ba];
    u64 f1b88;               /* 0x1b88 */
    u32 f1b90;
    u8 pad1b94[0xc];
} UnkStruct_02089994;

typedef struct {
    u8 f0[4];
    u16 name[0xb];
    u16 len;
    u8 pad1c[0x38];
} UnkOwner_02089994;

extern UnkStruct_02089994 *sWork_util_usb_search;
/* Next .bss word. The final free takes &sWork_util_usb_search from its own pool word, which CW
   only emits when the TU defines that global; it is defined in src/w29/DWCUtilUsbSearch_Stop.c
   (same original TU), so the address is spelled relative to the neighbour here. */
extern void *sWork_util_message_box[];
extern const UnkCfg_02089994 kScanParam_util_usb_search;
extern u8 kSsidPrefix_util_usb_search[];

void *DWCUtilHeap_Alloc(u32 size, s32 align);
void DWCUtilHeap_FreeAndClear(void *p);
u64 OS_GetTick(void);
s32 WM_Initialize(void *work, void (*cb)(void *), s32 a);
void WM_ReadStatus(volatile u16 *p);
u16 WM_GetDispersionScanPeriod(void);
void OS_GetOwnerInfo(UnkOwner_02089994 *o);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
BOOL DWCUtilUsbSearch_StartScan(void);
u32 DWCUtilTask_Add(s32 a, void (*cb)(void *), s32 b, s32 c);
void DWCUtilUsbSearch_WmCallback(void *msg);
void DWCUtilUsbSearch_DecideTask(void *task);

BOOL DWCUtilUsbSearch_Start(void (*cb)(s32 a)) {
    UnkOwner_02089994 owner;
    u64 t;

    sWork_util_usb_search = DWCUtilHeap_Alloc(sizeof(UnkStruct_02089994), 0x20);
    sWork_util_usb_search->cb = cb;
    t = OS_GetTick();
    sWork_util_usb_search->f1b88 = t;
    if (WM_Initialize(*(UnkStruct_02089994 * volatile *)&sWork_util_usb_search, DWCUtilUsbSearch_WmCallback, 3) == 2) {
        do {
            WM_ReadStatus(&sWork_util_usb_search->f13b8);
        } while (sWork_util_usb_search->f13b8 != 2);
        sWork_util_usb_search->cfg = kScanParam_util_usb_search;
        sWork_util_usb_search->cfg.buf = sWork_util_usb_search->ff00;
        sWork_util_usb_search->cfg.f8 = WM_GetDispersionScanPeriod();
        OS_GetOwnerInfo(&owner);
        MI_CpuCopy8(kSsidPrefix_util_usb_search, sWork_util_usb_search->cfg.f14, 8);
        sWork_util_usb_search->cfg.f1d = 1;
        MI_CpuCopy8(owner.name, sWork_util_usb_search->cfg.f20, owner.len * 2);
        if (DWCUtilUsbSearch_StartScan()) {
            sWork_util_usb_search->f1b90 = DWCUtilTask_Add(0, DWCUtilUsbSearch_DecideTask, 0, 0x78);
            return TRUE;
        }
    }
    DWCUtilHeap_FreeAndClear(&sWork_util_message_box[-1]);
    return FALSE;
}

#pragma thumb reset
