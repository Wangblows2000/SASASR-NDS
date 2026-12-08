#include <nitro/types.h>

#pragma thumb on

struct UnkRnd_020c44b8;

typedef void (*UnkCbFn_020c44b8)(struct UnkRnd_020c44b8 *r, const void *cell);

typedef struct UnkCbs_020c44b8 {
    u8 pad0[0x10];
    BOOL enabled;
    u32 type;
    UnkCbFn_020c44b8 pre;
    UnkCbFn_020c44b8 post;
} UnkCbs_020c44b8;

typedef struct UnkRnd_020c44b8 {
    UnkCbs_020c44b8 *cbs;
    u8 pad4[0x2c];
    BOOL draw;
} UnkRnd_020c44b8;

extern UnkRnd_020c44b8 *data_02126100;
void func_020c422c(const UnkCbs_020c44b8 *cbs, const void *cell);
void func_020c3dc4(const UnkCbs_020c44b8 *cbs, const void *cell);

typedef struct UnkObj_020c44b8 {
    u8 pad0[0x20];
    u32 flags;
} UnkObj_020c44b8;

UnkObj_020c44b8 *func_020c2e28(s32 handle);

void func_020c44b8(const void *cell, s32 handle) {
    UnkCbs_020c44b8 *cbs = data_02126100->cbs;
    if (cbs->enabled) {
        data_02126100->draw = TRUE;
        if (cbs->pre != 0) {
            cbs->pre(data_02126100, cell);
        }
        if (data_02126100->draw) {
            if (handle != -1) {
                u32 type = cbs->type;
                UnkObj_020c44b8 *obj = func_020c2e28(handle);
                obj->flags = (obj->flags & ~(1 << type)) | (1 << type);
            }
            switch (cbs->type) {
            case 0:
                func_020c422c(cbs, cell);
                break;
            case 1:
            case 2:
                func_020c3dc4(cbs, cell);
                break;
            case 3:
                break;
            }
        }
        if (cbs->post != 0) {
            cbs->post(data_02126100, cell);
        }
    }
}

#pragma thumb reset
