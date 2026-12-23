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

extern UnkWork_02089068 *data_02120364;

void func_020d5174(void *dst, s32 v, u32 n);
u16 func_020d0c24(const void *tab, const void *data, u32 n);
void func_02073f70(UnkWork_02089068 *w, s32 *en, void *buf);

void func_02089068(s32 idx) {
    u8 st = data_02120364->slot[idx].fe7;
    s32 mask = 1 << idx;
    BOOL set = FALSE;
    s32 i;
    s32 en[4];
    u8 buf; /* holds a pointer: the 4-byte store must be wider than the declared object, see below */

    func_020d5174(en, 0, 0x10);
    en[idx] = 1;
    if (idx <= 2) {
        if (data_02120364->slot[0].fef & mask) {
            set = TRUE;
        }
        if (st == 0xff && set) {
            data_02120364->slot[0].fef &= (u8)~mask;
            data_02120364->slot[1].fef &= (u8)~mask;
        } else if (st != 0xff && !set) {
            data_02120364->slot[0].fef |= (u8)mask;
            data_02120364->slot[1].fef |= (u8)mask;
        } else {
            goto calc;
        }
        en[1] = 1;
        en[0] = 1;
    }
calc:
    for (i = 0; i < 4; i++) {
        if (en[i]) {
            data_02120364->slot[i].crc = func_020d0c24(data_02120364->crctab, &data_02120364->slot[i], 0xfe);
        }
    }
    /*
     * With `void *buf` the compiler moves the store below the next two loads. It keeps the ROM's order only
     * when the object is declared smaller than the access; the real declaration is unknown.
     */
    *(void **)&buf = func_0208d638(0x100, 0x20);
    func_02073f70(data_02120364, en, *(void **)&buf);
    func_0208d650(&buf);
}

#pragma thumb reset
