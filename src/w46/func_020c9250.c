#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *arc;
    u32 id;
} UnkFileID_020c9250;

int func_020c774c(u32 idx, void *dst, int size, u32 ofs);
void func_020c77f0(UnkFileID_020c9250 *id);
BOOL func_020cb33c(void *file, UnkFileID_020c9250 id);
const char *func_020c7838(void);
void *func_020c7848(void);
void *func_020c7858(void);
BOOL func_020cb36c(void *file, const char *path, u32 mode);
BOOL func_020cb3c4(void *file, void *a, void *b);
u32 func_020c770c(u32 idx);

BOOL func_020c9250(u8 *o, u32 idx) {
    if (func_020c774c(idx, o + 0xb0, 0x40, 0) != 0x40) {
        return FALSE;
    }
    {
        UnkFileID_020c9250 id;
        func_020c77f0(&id);
        if (!func_020cb33c(o + 0x64, id)) {
            const char *path = func_020c7838();
            void *a;
            void *b;
            BOOL r1;
            BOOL r2;
            if (path == 0) {
                return FALSE;
            }
            a = func_020c7848();
            b = func_020c7858();
            if (a == 0) {
                return FALSE;
            }
            if (b == 0) {
                return FALSE;
            }
            r1 = func_020cb36c(o + 0x64, path, 1);
            r2 = func_020cb3c4(o + 0x64, a, b);
            if (!r1) {
                return FALSE;
            }
            if (!r2) {
                return FALSE;
            }
        }
    }
    *(u32 *)(o + 0xac) = func_020c770c(idx);
    return TRUE;
}

#pragma thumb reset
