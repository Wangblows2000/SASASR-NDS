// bss: 0x021203a0-0x021203a4
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *p;
} UnkHandle_0208ce60;

typedef struct {
    u8 obj[2][8];       /* 0x000 */
    u8 pool[0x660];     /* 0x010 */
    void *queue;        /* 0x670 */
    UnkHandle_0208ce60 files[2]; /* 0x674 */
} UnkStruct_021203a0;

extern void func_0208c580(UnkHandle_0208ce60 h);
extern void func_0208cb4c(void *q);
extern void func_0208d650(void *p);

UnkStruct_021203a0 *data_021203a0 = 0;

void func_0208ce60(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        func_0208c580(data_021203a0->files[i]);
    }
    func_0208cb4c(data_021203a0->queue);
    func_0208d650(&data_021203a0);
}

#pragma thumb reset
