#include <nitro/types.h>
#include <w31/ctx454.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 type;
    char str[0x100];
    char str2[0x10c];
} UnkInfo_02091548;

extern u8 data_0210ebc8[];
extern u8 data_0210ebcc[];
BOOL func_02075744(void);
void func_02075758(s32, s32);
void func_02091a70(void);
void func_02091b08(s32);
void func_020922a0(u32);
s32 func_0208fd10(s32);
BOOL func_020a35f0(void *, s32);
void func_020a3588(void *, s32, s32 *);
void func_020a3480(void *, s32, UnkInfo_02091548 *);
u8 func_02099e14(UnkInfo_02091548 *);
s32 func_0208f5b0(const void *key, char *buf, const void *src, s32 n);
s32 func_020e4670(const char *s, char **end, s32 base);
void func_02092c70(u32, s32, void *, u32, u32, u32, u32, u32, u32);
void func_02091d10(void);
void func_02094480(u32);

BOOL func_02091548(u32 a0, s32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3, u32 s4) {
    UnkInfo_02091548 info;
    s32 handle = -1;
    char buf[4];
    s32 id;
    u8 v;
    u8 w;
    if (func_02075744() || data_02120454.p->state != 3) {
        return FALSE;
    }
    func_02091a70();
    data_02120454.p->unk80 = a2;
    data_02120454.p->unk84 = a3;
    func_02091b08(4);
    id = func_0208fd10(a1);
    if (id == 0 || !func_020a35f0((u8 *)data_02120454.p + 0x1c, id)) {
        id = 0xb;
        goto fail;
    }
    func_020a3588((u8 *)data_02120454.p + 0x1c, id, &handle);
    func_020a3480((u8 *)data_02120454.p + 0x1c, handle, &info);
    if (info.type != 6) {
        id = 0xb;
        goto fail;
    }
    buf[0] = '0';
    if (func_02099e14(&info)) {
        id = 0x14;
        goto fail;
    }
    func_0208f5b0(data_0210ebc8, buf, info.str, 0x2f);
    v = (u8)func_020e4670(buf, NULL, 10);
    func_0208f5b0(data_0210ebcc, buf, info.str, 0x2f);
    w = (u8)func_020e4670(buf, NULL, 10);
    if (w == v) {
        id = 0xc;
        goto fail;
    }
    func_020922a0(3);
    func_02092c70(a0, id, func_02091d10, 0, s0, s1, s2, s3, s4);
    return TRUE;
fail:
    func_02075758(id, 0);
    ((void (*)(s32, u32, u32, u32, u32, u32))data_02120454.p->unk80)(id, 0, 1, 0, 0, data_02120454.p->unk84);
    if (data_02120454.p != NULL && data_02120454.p->state == 4) {
        func_02091b08(3);
        func_02094480(1);
    }
    return TRUE;
}

#pragma thumb reset
