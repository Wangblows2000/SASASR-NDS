#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 words[0x10];                    /* 0x00 */
    void *(*alloc)(s32 heap, u32 size); /* 0x40 */
    u32 unk44;
} UnkCfg_0207112c;

typedef struct {
    u32 state;  /* 0x00 */
    u8 *work;   /* 0x04 */
    u32 unk8;   /* 0x08 */
} UnkMgr_0207112c;

extern UnkMgr_0207112c data_0211bf84;
void func_020d5174(void *dst, u8 val, u32 n);
s32 func_020713a4(s32 a);
void func_020711d4(void);

s32 func_0207112c(UnkCfg_0207112c *cfg, u32 arg) {
    void *(*alloc)(s32 heap, u32 size) = cfg->alloc;
    s32 r;
    if (data_0211bf84.work != NULL) {
        return 2;
    }
    data_0211bf84.work = alloc(0, 0x13f4);
    if (data_0211bf84.work == NULL) {
        return 2;
    }
    func_020d5174(data_0211bf84.work, 0, 0x13f4);
    *(u32 *)(data_0211bf84.work + 0x1314) = arg;
    data_0211bf84.unk8 = 0;
    func_020d5174(data_0211bf84.work + 0x1008, 0, 0x1c4);
    *(u32 *)(data_0211bf84.work + 0x1008) = 0x4e84;
    *(UnkCfg_0207112c *)(data_0211bf84.work + 0x11cc) = *cfg;
    *(u16 *)(data_0211bf84.work + 0x11fe) = 0;
    *(u8 *)(data_0211bf84.work + 0x120b) = 0;
    *(s32 *)(data_0211bf84.work + 0x1004) = func_020713a4(1);
    r = *(s32 *)(data_0211bf84.work + 0x1004);
    if (r == 0) {
        data_0211bf84.state = 0;
        func_020711d4();
        return 0;
    }
    return r;
}

#pragma thumb reset
