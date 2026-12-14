#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkAddr_02093aa0;

typedef struct {
    u8 pad[0x10];
    void *unk10;
} UnkStruct_020996c0;

extern u8 data_02111854[];

void func_020d5074(s32 v, void *dst, u32 size);
UnkStruct_020996c0 *func_020996c0(void);
void func_020b1890(void *p, const u8 *name, s32 e, UnkAddr_02093aa0 *addr);
s32 func_020e1324(const void *a, const void *b, u32 n);
void func_020b0688(const u8 *name, s32 e, UnkAddr_02093aa0 *addr);

BOOL func_02093aa0(s32 unused, u32 ip, s32 port, u8 *name, s32 e) {
    BOOL ret = FALSE;
    UnkAddr_02093aa0 addr;
    u8 c;
    if (e == 0 || name == NULL) {
        return FALSE;
    }
    func_020d5074(0, &addr, 8);
    addr.family = 2;
    addr.addr = ip;
    addr.port = (u8)(port >> 8) | ((port << 8) & 0xff00);
    c = name[0];
    if ((c == 0xfe && name[1] == 0xfd) || c == 0x5c) {
        if (func_020996c0()->unk10 != NULL) {
            func_020b1890(func_020996c0()->unk10, name, e, &addr);
        }
    } else if (func_020e1324(name, data_02111854, 6) == 0) {
        func_020b0688(name, e, &addr);
    } else {
        switch (c) {
        case 0xfe:
            return FALSE;
        }
        return ret;
    }
    return TRUE;
}

#pragma thumb reset
