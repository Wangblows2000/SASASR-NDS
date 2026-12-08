#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 obj[2][8];       /* 0x000 */
    u8 pool[0x660];     /* 0x010 */
    void *queue;        /* 0x670 */
    void *files[2];     /* 0x674 */
    u8 pad67c[4];
} UnkStruct_021203a0;

extern UnkStruct_021203a0 *data_021203a0;
extern const char *data_0210e9a0[];
extern const char *data_0210e9a8[];
extern void *func_0208d638(u32 size, s32 align);
extern void *func_0208cb28(s32 n, void *start, u32 step);
extern s32 func_0207f178(void);
extern void *func_0208c4dc(const char *path, u32 *outSize, s32 align);
extern void func_020c45bc(void *obj, void *data);

void func_0208cdb0(void) {
    s32 i;
    data_021203a0 = func_0208d638(sizeof(UnkStruct_021203a0), 4);
    data_021203a0->queue = func_0208cb28(0x20, data_021203a0->pool, 0x30);
    if (func_0207f178() == 6) {
        for (i = 0; i < 2; i++) {
            data_021203a0->files[i] = func_0208c4dc(data_0210e9a0[i], NULL, 4);
            func_020c45bc(data_021203a0->obj[i], data_021203a0->files[i]);
        }
    } else {
        for (i = 0; i < 2; i++) {
            data_021203a0->files[i] = func_0208c4dc(data_0210e9a8[i], NULL, 4);
            func_020c45bc(data_021203a0->obj[i], data_021203a0->files[i]);
        }
    }
}

#pragma thumb reset
