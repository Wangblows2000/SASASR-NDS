#include <nitro/types.h>

typedef struct {
    vu32 cnt;
    vu32 _4;
    vu32 _8;
} UnkDmaCnt_020da690;

#define DMA_CNT_020da690 ((UnkDmaCnt_020da690 *)0x040000b8)
#define REG_ROMCNT_020da690 (*(vu32 *)0x040001a4)

extern u32 data_0212b6fc[4];
void func_020d4cb8(u32 ch);
void func_020d4cf4(u32 ch);

#pragma thumb on
void func_020da690(void) {
    u32 i;
    for (i = 0; i <= 3; i++) {
        u32 timing;
        data_0212b6fc[i] = DMA_CNT_020da690[i].cnt;
        timing = DMA_CNT_020da690[i].cnt & 0x38000000;
        switch (timing) {
        case 0x28000000:
            while (REG_ROMCNT_020da690 & 0x80000000) {
            }
            break;
        case 0x18000000:
        case 0x20000000:
            func_020d4cb8(i);
            break;
        default:
            if (!(DMA_CNT_020da690[i].cnt & 0x02000000)) {
                func_020d4cb8(i);
            } else {
                func_020d4cf4(i);
            }
            break;
        }
    }
}
#pragma thumb reset
