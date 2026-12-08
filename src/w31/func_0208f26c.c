#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 size;
    u32 type;
    u8 *data;
} UnkInfo_0208f26c;
typedef struct {
    u32 w[5];
    u32 len;
    u8 *body;
} UnkEntry_0208f26c;
BOOL func_02075744(void);
s32 func_0208ef90(UnkInfo_0208f26c *);

s32 func_0208f26c(UnkEntry_0208f26c *out, u32 idx) {
    UnkInfo_0208f26c info;
    s32 r;
    UnkEntry_0208f26c *p;
    u8 *end;
    if (func_02075744()) {
        return 1;
    }
    r = func_0208ef90(&info);
    if (r != 0) {
        return r;
    }
    switch (info.type) {
    case 0:
        return 0x10;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
    if (out == 0) {
        return 2;
    }
    if (idx >= *(u32 *)info.data) {
        return 2;
    }
    p = (UnkEntry_0208f26c *)(info.data + 8);
    while (idx--) {
        p = (UnkEntry_0208f26c *)((u8 *)p + 0x18 + p->len);
    }
    end = (u8 *)p + 0x18 + p->len;
    if (end > info.data + info.size) {
        return 2;
    }
    *out = *p;
    out->body = (u8 *)p + 0x18;
    return 0;
}

#pragma thumb reset
