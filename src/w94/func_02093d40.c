#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[2];
    u32 unk4;
} UnkStruct_02091ad0;

u8 *func_020996c0(void);
s32 func_02099bbc(void);
void func_020996cc(u32);
void func_02099d50(void);
BOOL func_02096844(u32);
void func_02093d1c(char *, s32);
char *func_020af190(u32, u16, char *);
s32 func_020ad554(u32, void *, char *, char *, s32, s32, u32, s32);
void func_02097f14(s32);
s32 func_02091a54(void);
void func_02093f80(s32, s32);
u32 *func_02091a94(s32);
UnkStruct_02091ad0 *func_02091ad0(s32);
void func_0209a7e0(u8);
void func_020ad774(u32, UnkStruct_02091ad0 *);
void func_02096960(u32);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F16(o) (*(u16 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))

void func_02093d40(u32 a0, s32 a1) {
    char buf[0x18];
    if ((func_020996c0() == NULL || (F32(0x61c) != 6 && F32(0x61c) != 0xf)) && F32(0x5a8) != 0xf) {
        return;
    }
    {
        if (a1 != 0) {
            s32 ret;
            u8 *w;
            char *url;
            if (func_02099bbc() == 1) {
                func_020996cc(1);
                return;
            }
            if (F32(0x5a8) == 0xf) {
                func_02099d50();
                return;
            }
            if (a1 == 5) {
                return;
            }
            if (a1 == 6) {
                F8(0xc)++;
                if (F8(0xc) > 5) {
                    F8(0xc) = 0;
                    func_02096844(F32(0x554));
                    return;
                }
                func_02093d1c(buf, 0x18);
                w = func_020996c0();
                url = func_020af190(F32(0x564), F16(0x568), NULL);
                ret = func_020ad554(**(u32 **)(w + 4), NULL, url, buf, -1, 0x1388, F32(8), 0);
                if (ret == 1) {
                    func_02097f14(ret);
                    return;
                }
                if (ret != 0) {
                    if (func_02096844(F32(0x554))) {
                        return;
                    }
                }
            } else {
                if (func_02096844(F32(0x554))) {
                    return;
                }
            }
        } else {
            UnkStruct_02091ad0 *e;
            u32 *p;
            s32 id = func_02091a54();
            if (id == -1) {
                func_02093f80(6, 0xfffeabc4);
                return;
            }
            p = func_02091a94(id);
            e = func_02091ad0(id);
            *p = a0;
            e->unk0 = id;
            if (F32(0x5a8) != 0xf) {
                e->unk1 = F8(0x56a);
                e->unk4 = F32(0x554);
            } else {
                e->unk1 = F8(0x5c2);
                e->unk4 = F32(0x5ac);
            }
            func_0209a7e0(e->unk1);
            func_020ad774(a0, e);
            if (F32(0x61c) == 0xf || F32(0x5a8) == 0xf) {
                func_02096960(0);
            } else {
                func_02096960(1);
            }
        }
    }
}

#pragma thumb reset
