// cc: 2.0/sp2
// bss: 0x0211ecf0-0x0211ed40
#include <nitro/types.h>

#pragma thumb on
#pragma opt_dead_assignments off

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} SockAddr_0207a198;

typedef struct {
    u8 b[8];
} Id8_0207a198;

typedef struct {
    u8 f0;
    u8 pad1[0x10 - 1];
    s32 f10;
    s32 f14;
    u8 pad18[4];
    s32 f1c;
    u8 pad20[0x34 - 0x20];
    s32 f34;
    s32 f38;
    u8 pad3c[0x50 - 0x3c];
} UnkStruct_0211ecf0_0207a198;

typedef struct {
    u8 pad0[0xc];
    u32 fc;
} UnkStruct_0210d514_0207a198;

typedef struct {
    u32 w[0x95];
} UnkStruct_0211ef44_0207a198;

typedef struct {
    u8 pad0[0x14];
    s8 f14;
} UnkStruct_0211f030_0207a198;

extern UnkStruct_0210d514_0207a198 data_0210d514;
extern UnkStruct_0211ef44_0207a198 data_0211ef44;
extern UnkStruct_0211f030_0207a198 data_0211f030;
extern u8 data_0211f1b0[];
extern u8 data_0211fa24[];
extern u8 data_0211ed40[];
extern u8 data_0211f224[];
extern Id8_0207a198 data_0211f1c0;
extern u8 data_0211f1c8[];

/* Defined here: the target keeps two literal-pool words for this object. */
UnkStruct_0211ecf0_0207a198 data_0211ecf0 = {0};

void func_020d6ec8(u32 ms);
s32 func_0207958c(void);
s32 func_02079238(void);
void func_0207c198(void);
u32 func_0207bf18(void);
s32 func_020b89d8(s32, s32, s32);
s32 func_020b89f8(s32, SockAddr_0207a198 *);
s32 func_020b8a6c(s32, void *, s32, s32, SockAddr_0207a198 *);
void func_020b8b40(s32);
void func_02079c8c(void *, SockAddr_0207a198 *);
BOOL func_02079ac0(void *, void *);
s32 func_02079be4(void *);
void func_02079874(s32, SockAddr_0207a198 *, void *, s32);
s32 func_02079b94(void *, s32, void *, void *);
Id8_0207a198 *func_02079940(void *, s32 *, s32 *);
void func_0207bef0(void *, void *, u32);
s32 func_02079a98(void *, s32, void *, s32);
s32 func_02079974(void *, s32, void *, s32, void *);
s32 func_0207903c(void);
s32 func_0207a010(void);
BOOL func_02079d88(void *);

s32 func_0207a198(void)
{
    SockAddr_0207a198 sa;
    SockAddr_0207a198 from;
    s32 type;
    s32 len;
    u32 now;
    u32 t;
    s32 ret;
    s32 retry;
    s32 sock;
    BOOL done;
    Id8_0207a198 *id;

    sock = 0;
    ret = -5;
    t = 0;
    retry = 0;
    done = FALSE;
    data_0211ecf0.f1c = 1;
    while (!done && data_0211ecf0.f10 == 0) {
        func_020d6ec8(500);
        switch (data_0211ecf0.f1c) {
        case 1:
            ret = func_0207958c();
            if (ret != 1) {
                done = TRUE;
                break;
            }
            data_0211ecf0.f38 = 3;
            func_0207c198();
            data_0211ecf0.f1c = 2;
            break;
        case 2:
            ret = func_02079238();
            if (ret != 1) {
                done = TRUE;
                break;
            }
            data_0211ecf0.f1c = 3;
            break;
        case 3:
            sock = func_020b89d8(2, 2, 0);
            if (sock < 0) {
                ret = -2;
                done = TRUE;
                break;
            }
            __clear(&sa, sizeof(sa));
            sa.len = 8;
            sa.family = 2;
            sa.port = 0x1e6;
            sa.addr = 0;
            ret = func_020b89f8(sock, &sa);
            if (ret < 0) {
                ret = -2;
                done = TRUE;
                break;
            }
            data_0211ecf0.f1c = 4;
            break;
        case 4:
            if (func_0207bf18() >= data_0210d514.fc) {
                func_020b8b40(sock);
                ret = -3;
                done = TRUE;
                break;
            }
            from.len = 8;
            func_02079c8c(data_0211f1b0, &from);
            if (func_020b8a6c(sock, data_0211fa24, 0x800, 4, &from) > 0 && func_02079ac0(data_0211fa24, data_0211ed40)) {
                data_0210d514.fc = func_0207bf18() + 30000;
                data_0211ecf0.f1c = 5;
                data_0211ecf0.f38 = 4;
                func_0207c198();
            }
            break;
        case 5:
            data_0211ecf0.f14 = func_02079be4(data_0211fa24);
            func_02079874(sock, &from, data_0211fa24, data_0211ecf0.f14);
            t = func_0207bf18();
            data_0211ecf0.f1c = 6;
            break;
        case 6:
            if (func_0207bf18() >= data_0210d514.fc) {
                func_020b8b40(sock);
                ret = -4;
                done = TRUE;
                break;
            }
            if (func_020b8a6c(sock, data_0211fa24, 0x800, 4, &from) > 0 && func_02079b94(data_0211fa24, 3, data_0211f224, data_0211f1b0)) {
                id = func_02079940(data_0211f224, &type, &len);
                if (type == 0x101) {
                    now = func_0207bf18();
                    data_0211f1c0 = *id;
                    func_0207bef0(data_0211f1c8, &now, 4);
                    retry = 0;
                    data_0211ecf0.f1c = 7;
                    data_0211ecf0.f38 = 5;
                    data_0210d514.fc = -1;
                    func_0207c198();
                }
                id = 0; /* dead store: keeps this join block a separate branch target */
                break;
            }
            if (func_0207bf18() >= t + 1000) {
                data_0211ecf0.f1c = 5;
            }
            break;
        case 7:
            data_0211ecf0.f34 = func_02079a98(data_0211f224, 0x102, data_0211f1c8, 8);
            data_0211ecf0.f14 = func_02079974(data_0211fa24, 4, data_0211f224, data_0211ecf0.f34, data_0211f1b0);
            func_02079874(sock, &from, data_0211fa24, data_0211ecf0.f14);
            t = func_0207bf18();
            __clear(&data_0211ef44, sizeof(data_0211ef44));
            data_0211ecf0.f1c = 8;
            break;
        case 8:
            if (func_020b8a6c(sock, data_0211fa24, 0x800, 4, &from) > 0 &&
                (data_0211ecf0.f34 = func_02079b94(data_0211fa24, 5, data_0211f224, &data_0211f1c0)) != 0 &&
                func_02079d88(data_0211f224)) {
                if (data_0211f030.f14 != 0) {
                    data_0211ecf0.f0 = 1;
                } else {
                    data_0211ecf0.f0 = 0;
                }
                retry = 0;
                data_0211ecf0.f1c = 9;
                break;
            }
            if (func_0207bf18() >= t + 1000) {
                if (++retry >= 10) {
                    func_020b8b40(sock);
                    ret = -2;
                    done = TRUE;
                    break;
                }
                data_0211ecf0.f1c = 7;
            }
            break;
        case 9:
            data_0211ecf0.f34 = func_02079a98(data_0211f224, 0x301, (void *)(u32)&data_0211ecf0, 1);
            data_0211ecf0.f14 = func_02079974(data_0211fa24, 6, data_0211f224, data_0211ecf0.f34, &data_0211f1c0);
            if (func_0207903c() != 7) {
                t = func_0207bf18() + 1000;
                retry = 10;
                data_0211ecf0.f1c = 10;
                break;
            }
            func_02079874(sock, &from, data_0211fa24, data_0211ecf0.f14);
            t = func_0207bf18();
            data_0211ecf0.f1c = 10;
            break;
        case 10:
            if (func_0207bf18() >= t + 1000) {
                if (++retry >= 10) {
                    done = TRUE;
                    ret = func_0207a010();
                    break;
                }
                data_0211ecf0.f1c = 9;
            }
            break;
        }
    }
    if (sock != 0) {
        func_020b8b40(sock);
    }
    if (data_0211ecf0.f10 != 0) {
        ret = -8;
    }
    return ret;
}

#pragma opt_dead_assignments reset
#pragma thumb reset
