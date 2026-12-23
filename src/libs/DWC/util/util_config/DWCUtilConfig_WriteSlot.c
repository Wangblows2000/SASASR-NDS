#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xe7];
    u8 fe7;
    u8 pade8[0xef - 0xe8];
    u8 fef;
    u8 padf0[0xfe - 0xf0];
    u16 crc;
} UnkSlot_02089068;

typedef struct {
    UnkSlot_02089068 slot[4];
    u8 pad400[0x4f8 - 0x400];
    u8 crctab[1];
} UnkWork_02089068;

extern UnkWork_02089068 *sWork_util_config;

void MI_CpuFill8(void *dst, s32 v, u32 n);
u16 MATH_CalcCRC16(const void *tab, const void *data, u32 n);
void DWCi_BACKUPlWritePage(UnkWork_02089068 *w, s32 *en, void *buf);

void DWCUtilConfig_WriteSlot(s32 idx) {
    u8 st = sWork_util_config->slot[idx].fe7;
    s32 mask = 1 << idx;
    BOOL set = FALSE;
    s32 i;
    s32 en[4];
    u8 buf; /* holds a pointer: the 4-byte store must be wider than the declared object, see below */

    MI_CpuFill8(en, 0, 0x10);
    en[idx] = 1;
    if (idx <= 2) {
        if (sWork_util_config->slot[0].fef & mask) {
            set = TRUE;
        }
        if (st == 0xff && set) {
            sWork_util_config->slot[0].fef &= (u8)~mask;
            sWork_util_config->slot[1].fef &= (u8)~mask;
        } else if (st != 0xff && !set) {
            sWork_util_config->slot[0].fef |= (u8)mask;
            sWork_util_config->slot[1].fef |= (u8)mask;
        } else {
            goto calc;
        }
        en[1] = 1;
        en[0] = 1;
    }
calc:
    for (i = 0; i < 4; i++) {
        if (en[i]) {
            sWork_util_config->slot[i].crc = MATH_CalcCRC16(sWork_util_config->crctab, &sWork_util_config->slot[i], 0xfe);
        }
    }
    /*
     * With `void *buf` the compiler moves the store below the next two loads. It keeps the ROM's order only
     * when the object is declared smaller than the access; the real declaration is unknown.
     */
    *(void **)&buf = DWCUtilHeap_Alloc(0x100, 0x20);
    DWCi_BACKUPlWritePage(sWork_util_config, en, *(void **)&buf);
    DWCUtilHeap_FreeAndClear(&buf);
}

#pragma thumb reset
