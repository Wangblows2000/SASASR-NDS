#include <nitro/types.h>
#include "w16/res.h"

#pragma thumb on

extern char data_0210921c[];
extern char data_0210916c[];
extern char data_02109184[];
extern char data_021091c8[];
extern char data_021091d8[];
extern char data_021091e8[];
void func_02028d7c(const char *fmt, ...);

static inline BOOL IsActive_02056600(UnkRes_w16 *r) {
    if (r == NULL) {
        return FALSE;
    }
    if (data_02118b2c.f14 == r) {
        return TRUE;
    }
    if (data_02118b2c.f4 == r) {
        return TRUE;
    }
    return FALSE;
}

s32 func_02056600(void) {
    u32 i;
    func_02028d7c(data_0210921c);
    for (i = 0; i < data_02118b2c.count; i++) {
        UnkRes_w16 *r = data_02118b2c.items[i];
        func_02028d7c(data_0210916c, r->name, r->hash);
        func_02028d7c(data_02109184, r->f8, r->fc - r->f4, r->f8 - (r->fc - r->f4), r->f4, r->f4 + r->f8);
        if (r->loaded) {
            func_02028d7c(data_021091c8);
        }
        if (IsActive_02056600(r)) {
            func_02028d7c(data_021091d8);
        }
        func_02028d7c(data_021091e8);
    }
    func_02028d7c(data_021091e8);
    return 0;
}

#pragma thumb reset
