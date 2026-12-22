// cc: 2.0/sp1p5
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 len;
    u8 ssid[0x20];
    u8 pad24[4];
    u8 bssid[6];
    u16 f2e;
} UnkStruct_020793c0_Ent;

typedef struct {
    u32 count;
    UnkStruct_020793c0_Ent e[1];
} UnkStruct_020793c0;

extern char data_0210d580[];

void func_020e1294(void *dst, const void *src, u32 n);
u32 func_020e378c(const char *s);
s32 func_020e1324(const void *a, const void *b, u32 n);

BOOL func_020793c0(UnkStruct_020793c0 *a, UnkStruct_020793c0 *b, u32 *out) {
    u8 *p;
    BOOL found = FALSE;
    BOOL ret = FALSE;
    BOOL f1;
    BOOL f2;
    u32 n;
    u32 i;
    UnkStruct_020793c0_Ent *ea = a->e;
    UnkStruct_020793c0_Ent *eb = b->e;
    u32 j;
    u32 len;

    for (i = found; i < a->count; i++) {
        char buf[0x22] = {0};
        func_020e1294(buf, ea->ssid, 0x20);
        buf[ea->len] = 0;
        n = b->count;
        j = 0;
        if (j < n) {
        p = (u8 *)ea;
        p += 0x28;
        len = ea->len;
        do {
            if (len == 0 || len > 0x20) {
                break;
            }
            if (len == 1 && (ea->ssid[0] == 0 || ea->ssid[0] == 0x20)) {
                break;
            }
            if (func_020e1324(buf, eb->ssid, func_020e378c(buf)) == 0 &&
                func_020e1324(p, eb->bssid, 6) == 0 &&
                ea->f2e != eb->f2e && ea->f2e == 0) {
                found = TRUE;
                break;
            }
            j++;
            eb++;
        } while (j < n);
        }
        if (found) {
            break;
        }
        ea++;
        eb = b->e;
    }
    if (!found) {
        char buf2[0x22] = {0};
        f1 = FALSE;
        f2 = FALSE;
        ea = a->e;
        eb = b->e;
        for (j = f1; j < b->count; j++, eb++) {
            func_020e1294(buf2, eb->ssid, 0x20);
            buf2[eb->len] = 0;
            if (func_020e1324(buf2, data_0210d580, func_020e378c(data_0210d580)) == 0 && eb->f2e == 0) {
                f2 = TRUE;
                break;
            }
        }
        for (i = 0; i < a->count; i++, ea++) {
            func_020e1294(buf2, ea->ssid, 0x20);
            buf2[ea->len] = 0;
            if (func_020e378c(buf2) == func_020e378c(data_0210d580) &&
                func_020e1324(buf2, data_0210d580, func_020e378c(data_0210d580)) == 0 && ea->f2e == 0) {
                f1 = TRUE;
                break;
            }
        }
        if (f1 && !f2) {
            found = TRUE;
        }
    }
    if (found) {
        *out = i;
        ret = TRUE;
    }
    return ret;
}

#pragma thumb reset
