#include <nitro/types.h>
#include <w46/fs.h>

#pragma thumb on

u32 func_020d83fc(void);
void func_020d8410(u32 old);
int func_020cafb4(UnkArc_020cabbc *arc);
int func_020dae04(int a, const char *b, const char *c);

static inline BOOL isLoaded_020cabbc(UnkArc_020cabbc *arc) {
    BOOL r;
    if (arc->flags & 2) {
        r = TRUE;
    } else {
        r = FALSE;
    }
    return r;
}

UnkArc_020cabbc *func_020cabbc(const char *name, const char *s) {
    u32 en = func_020d83fc();
    UnkArc_020cabbc *arc;
    for (arc = data_0212924c.list; arc != 0; arc = arc->next) {
        if (isLoaded_020cabbc(arc) != FALSE) {
            int len = func_020cafb4(arc);
            if (func_020dae04(len, name, s) == 0 && s[len] == 0) {
                break;
            }
        }
    }
    func_020d8410(en);
    return arc;
}

#pragma thumb reset
