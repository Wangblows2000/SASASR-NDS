// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

extern u8 sFileSystem[];
void FS_Init(u32 a);
u32 FS_TryLoadTable(void *buf, u32 size);
void *_Znam(u32 size);

static inline u16 EnableIrq(void) {
    u16 prev = *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 1;
    return prev;
}

static inline BOOL IsMode2(void) {
    BOOL r = TRUE;
    if (*(u16 *)0x02fffc40 != 2) {
        r = FALSE;
    }
    return r;
}

void FileSystem_Init(void) {
    u32 size;

    if (sFileSystem[0]) {
        return;
    }
    sFileSystem[0] = 1;
    sFileSystem[1] = IsMode2() ? 1 : 0;
    (void)EnableIrq();
    FS_Init(2);
    if (!IsMode2()) {
        size = FS_TryLoadTable(NULL, 0);
        FS_TryLoadTable(_Znam(size), size);
    }
}

#pragma thumb reset
