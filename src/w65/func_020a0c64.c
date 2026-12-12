#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020a0c64 {
    u8 pad0[0x10];
    s32 state;          /* 0x010 */
    u8 pad14[0x3c - 0x14];
    s32 unk3C;          /* 0x03c */
    u8 pad40[0x4c - 0x40];
    s32 sock;           /* 0x04c */
    u8 pad50[0x120 - 0x50];
    s32 done;           /* 0x120 */
    u8 pad124[0x12c - 0x124];
    void *unk12C;       /* 0x12c */
    u8 pad130[0x150 - 0x130];
    s32 busy;           /* 0x150 */
} UnkStruct_020a0c64;

void func_020a1f80(UnkStruct_020a0c64 *c);
void func_020a201c(UnkStruct_020a0c64 *c);
void func_020a20c8(UnkStruct_020a0c64 *c);
void func_020a2138(UnkStruct_020a0c64 *c);
void func_020a22b8(UnkStruct_020a0c64 *c);
void func_020a23a4(UnkStruct_020a0c64 *c);
void func_020a25a8(UnkStruct_020a0c64 *c);
void func_020a2638(UnkStruct_020a0c64 *c);
void func_020a2760(UnkStruct_020a0c64 *c);
void func_020a2b38(UnkStruct_020a0c64 *c);
void func_020a2ec4(UnkStruct_020a0c64 *c);
void func_0209f650(UnkStruct_020a0c64 *c);
BOOL func_0209bfb0(s32 sock);
void func_020a0bec(UnkStruct_020a0c64 *c);
void func_0209ef14(UnkStruct_020a0c64 *c);
BOOL func_0209f4e0(UnkStruct_020a0c64 *c);

s32 func_020a0c64(UnkStruct_020a0c64 *c) {
    s32 done;
    if (c->busy != 0) {
        return 0;
    }
    c->busy = 1;
    if (c->state == 0) {
        func_020a1f80(c);
    }
    if (c->state == 1) {
        func_020a201c(c);
    }
    if (c->state == 2) {
        func_020a20c8(c);
    }
    if (c->state == 3) {
        func_020a2138(c);
    }
    if (c->state == 4) {
        func_020a22b8(c);
    }
    if (c->state == 5) {
        func_020a23a4(c);
    }
    if (c->state == 6) {
        func_020a25a8(c);
    }
    if (c->state == 7) {
        func_020a2638(c);
    }
    if (c->state == 8) {
        func_020a2760(c);
    }
    if (c->state == 9) {
        func_020a2b38(c);
    }
    if (c->state == 10) {
        func_020a2ec4(c);
    }
    if (c->unk12C != NULL) {
        func_0209f650(c);
    }
    done = c->done;
    if (c->unk3C == 0x12 && done == 0 && !func_0209bfb0(c->sock)) {
        c->done = 1;
    }
    if (c->done != 0) {
        func_020a0bec(c);
        func_0209ef14(c);
        func_0209f4e0(c);
    } else {
        c->busy = 0;
    }
    return done;
}

#pragma thumb reset
