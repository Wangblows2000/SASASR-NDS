#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[2];
    u16 unk2;
    u32 unk4;
} UnkAddr_02098b0c;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[6];
    u32 unk8;
} UnkReq_02098b0c;

typedef struct {
    u8 pad0[0x18];
    u32 unk18;
} UnkEnt_02098b0c;

u8 *func_020996c0(void);
s32 func_02099bbc(void);
void func_020996cc(u32);
BOOL func_02096844(u32);
BOOL func_02096874(u32);
void func_02093d1c(char *, s32);
char *func_020af190(u32, u16, char *);
s32 func_020ad554(u32, void *, char *, char *, s32, s32, u32, s32);
void func_02097f14(s32);
UnkEnt_02098b0c *func_020999c4(u32);
s32 func_02097edc(s32);
BOOL func_02098de0(u32);
void func_02094e1c(UnkReq_02098b0c *);
BOOL func_02097e9c(void);
u64 func_020d7dd8(void);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F16(o) (*(u16 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))
#define F64(o) (*(u64 *)(func_020996c0() + (o)))

void func_02098b0c(s32 a, u32 b, UnkAddr_02098b0c *addr, UnkReq_02098b0c *req) {
    char buf[0x18];
    u64 now;
    s32 ret;
    u8 *w;
    char *url;
    u16 port;

    if ((F32(0x61c) != 5 && F32(0x61c) != 0xe) || req == NULL) {
        return;
    }
    if (a == 0) {
        req->unk8 = 0;
        if (req->unk0 != 0) {
            F32(0x564) = addr->unk4;
            port = addr->unk2;
            F16(0x568) = ((port >> 8) & 0xff) | ((port << 8) & 0xff00);
            F8(0x5f8) = 0;
            F32(0x5fc) = 0;
            F64(0x600) = 0;
            func_020996cc(F32(0x61c) == 0xe ? 0xf : 6);
            F8(0xc) = 0;
            func_02093d1c(buf, 0x18);
            w = func_020996c0();
            url = func_020af190(F32(0x564), F16(0x568), NULL);
            ret = func_020ad554(**(u32 **)(w + 4), NULL, url, buf, -1, 0x1388, F32(8), 0);
            if (F32(0x5a4) != 0 && ret != 0) {
                func_020999c4(F32(0x554))->unk18++;
                func_02099bbc();
                func_020996cc(1);
                return;
            }
            if (ret == 1) {
                func_02097f14(ret);
                return;
            }
            if (ret == 0) {
                goto end;
            }
            if (func_02096844(F32(0x554))) {
                return;
            }
            return;
        }
        if (addr != NULL) {
            F32(0x564) = addr->unk4;
            port = addr->unk2;
            F16(0x568) = ((port >> 8) & 0xff) | ((port << 8) & 0xff00);
        }
        now = func_020d7dd8();
        F64(0x608) = now;
        func_020996cc(6);
        return;
    }
    if (req->unk8 == 0) {
        return;
    }
    if (F32(0x5a4) != 0) {
        func_020999c4(F32(0x554))->unk18++;
        func_02099bbc();
        func_020996cc(1);
        return;
    }
    ret = func_02097edc(a);
    if (ret != 2 && ret != 1 && ret != 3) {
        return;
    }
    if (req->unk0 == 0) {
        if (ret == 1 || ret == 3 || (ret == 2 && req->unk1 >= 1)) {
            req->unk8 = 0;
            if (func_02098de0(0)) {
                if (func_02096874(F32(0x554))) {
                    return;
                }
            }
            return;
        }
        req->unk1++;
        func_02094e1c(req);
        if (func_02097e9c()) {
            return;
        }
        return;
    }
    now = func_020d7dd8();
    F64(0x600) = now;
    if (ret == 1 || ret == 3 || (ret == 2 && F8(0x5f8) >= 1)) {
        req->unk8 = 0;
        if (F8(0x15) == 3 || F8(0x15) == 2) {
            if (!func_02098de0(1)) {
                return;
            }
        } else if (!func_02098de0(0)) {
            return;
        }
        F8(0x5f8) = 0;
        F32(0x5fc) = 0;
        F64(0x600) = 0;
        if (func_02096844(F32(0x554))) {
            return;
        }
    }
end:;
}

#pragma thumb reset
