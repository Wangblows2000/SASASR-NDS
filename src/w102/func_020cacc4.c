#include <nitro/types.h>
#include <w46/fs.h>

#pragma thumb on

extern char data_0212935c[];
extern const char data_02113a64[];

int func_020cac8c(char *dst, int n, const char *src, int max, BOOL *over);
UnkArc_020cabbc *func_020cabbc(const char *name, int len);
int func_020cb238(char *buf, int pos);
int func_020cb254(char *path);

static inline BOOL IsSep_020cacc4(u32 c) {
    BOOL r = TRUE;
    if (c != '/' && c != '\\') {
        r = FALSE;
    }
    return r;
}

static inline BOOL IsLead_020cacc4(const char *s) {
    BOOL r = FALSE;
    if ((u32)(((u8)s[0] ^ 0x20) - 0xa1) < 0x3c) {
        if (s[1] != 0x7f && (u8)(s[1] - 0x40) <= 0xbc) {
            r = TRUE;
        }
    }
    return r;
}

UnkArc_020cabbc *func_020cacc4(const char *path, u32 *id, char *buf) {
    UnkArc_020cabbc *arc;
    BOOL over;
    int pos;
    int i;

    pos = 0;
    over = FALSE;
    if (data_0212924c.arc == 0) {
        data_0212924c.arc = data_0212924c.list;
        data_0212924c.dirId = 0;
        data_0212924c.pos = 0;
        data_0212924c.pad0a = 0;
        data_0212935c[0] = 0;
    }
    if ((u8)path[0] == '/' || (u8)path[0] == '\\') {
        path++;
        arc = data_0212924c.arc;
        if (id != 0) {
            *id = 0;
        }
    } else {
        i = 0;
        for (;;) {
            u32 c = (u8)path[i];
            if (c == 0 || c == '/' || c == '\\') {
                arc = data_0212924c.arc;
                if (id != 0) {
                    *id = data_0212924c.dirId;
                }
                if (buf != 0 && data_0212924c.dirId == 0 && data_0212935c[0] != 0) {
                    pos += func_020cac8c(buf, 0x104, data_0212935c, 0x104, &over);
                    pos += func_020cac8c(buf + pos, 0x104 - pos, data_02113a64, 1, &over);
                }
                break;
            } else if (c == ':') {
                arc = func_020cabbc(path, i);
                path += i + 1;
                if ((u8)path[0] == '/' || (u8)path[0] == '\\') {
                    path++;
                }
                if (id != 0) {
                    *id = 0;
                }
                break;
            } else {
                i = i + 1 + (((c ^ 0x20) - 0xa1) < 0x3c ? 1 : 0);
            }
        }
    }
    if (buf != 0) {
        i = 0;
        while (!over) {
            char c = path[i];
            if (c != 0 && !IsSep_020cacc4((u8)c)) {
                i += IsLead_020cacc4(&path[i]) ? 2 : 1;
            } else {
                if (i == 0 || (i == 1 && path[0] == '.')) {
                } else if (i == 2 && path[0] == '.' && path[1] == '.') {
                    if (pos > 0) {
                        pos--;
                    }
                    pos = func_020cb238(buf, pos) + 1;
                } else {
                    pos += func_020cac8c(buf + pos, 0x104 - pos, path, i, &over);
                    if (c != 0) {
                        pos += func_020cac8c(buf + pos, 0x104 - pos, data_02113a64, 1, &over);
                    }
                }
                if (c == 0) {
                    break;
                }
                path += i + 1;
                i = 0;
            }
        }
        buf[pos] = 0;
        func_020cb254(buf);
    }
    if (over) {
        arc = 0;
    }
    return arc;
}

#pragma thumb reset
