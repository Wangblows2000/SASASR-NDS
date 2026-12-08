#include <nitro/types.h>

#pragma thumb on

struct UnkRnd_020c444c;

typedef void (*UnkCbFn_020c444c)(struct UnkRnd_020c444c *r, const void *cell);

typedef struct UnkCbs_020c444c {
    u8 pad0[0x10];
    BOOL enabled;
    u32 type;
    UnkCbFn_020c444c pre;
    UnkCbFn_020c444c post;
} UnkCbs_020c444c;

typedef struct UnkRnd_020c444c {
    UnkCbs_020c444c *cbs;
    u8 pad4[0x2c];
    BOOL draw;
} UnkRnd_020c444c;

extern UnkRnd_020c444c *data_02126100;
void func_020c422c(const UnkCbs_020c444c *cbs, const void *cell);
void func_020c3dc4(const UnkCbs_020c444c *cbs, const void *cell);

void func_020c444c(const void *cell) {
    UnkCbs_020c444c *cbs = data_02126100->cbs;
    if (cbs->enabled) {
        data_02126100->draw = TRUE;
        if (cbs->pre != 0) {
            cbs->pre(data_02126100, cell);
        }
        if (data_02126100->draw) {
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
