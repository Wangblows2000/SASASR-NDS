// flags: -O2,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

#define REG_CARDCNT_020ca0a4 (*(vu32 *)0x040001a4)
#define REG_CARDDATA_020ca0a4 (*(vu32 *)0x04100010)

extern u32 sCachedPageOffset_card_rom;
extern u8 sCachePage_card_rom[];

void CARDi_SetRomOpReadPage1(u32 page);
void CARDi_ReadRomIDCore(void);
void CARDi_CheckPulledOutCore(void);
void MI_CpuCopy8(const void *src, void *dst, u32 size);

#pragma opt_propagation off
#pragma thumb on
static inline void ReadData_020ca0a4(u32 *buf)
{
    u32 i = 0;
    u32 cnt;
    do {
        cnt = REG_CARDCNT_020ca0a4;
        if (cnt & 0x800000) {
            u32 d = REG_CARDDATA_020ca0a4;
            if (i < 0x80) {
                buf[i++] = d;
            }
        }
    } while (cnt & 0x80000000);
}

u32 CARDi_ReadRomWithCPU(void *unused, void *dst, u32 src, u32 len)
{
    u32 total = len;
    u32 cached = sCachedPageOffset_card_rom;

    while (len != 0) {
        u32 *buf = dst;
        u32 n = 0x200;
        u32 page = src & ~0x1ff;

        if (page == cached) {
            buf = (u32 *)sCachePage_card_rom;
        } else {
            if (page != src || ((u32)dst & 3) != 0 || len < n) {
                cached = page;
                buf = (u32 *)sCachePage_card_rom;
            }
            CARDi_SetRomOpReadPage1(page);
            ReadData_020ca0a4(buf);
        }
        if (buf == (u32 *)sCachePage_card_rom) {
            u32 ofs = src - page;
            n = 0x200 - ofs;
            if (len <= n) {
                n = len;
            }
            MI_CpuCopy8(sCachePage_card_rom + ofs, dst, n);
        }
        dst = (u8 *)dst + n;
        src += n;
        len -= n;
    }
    CARDi_ReadRomIDCore();
    CARDi_CheckPulledOutCore();
    sCachedPageOffset_card_rom = cached;
    return total;
}
#pragma thumb reset
