#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 id;
    u64 altId;
    u16 num;
} UnkStruct_02071c70_In;

typedef struct {
    u8 language;
    u8 color;
    u8 month;
    u8 day;
    u16 nick[11];
    u16 nickLen;
    u16 comment[27];
    u16 commentLen;
} UnkOwner_02071c70;

typedef struct {
    u32 year;
    u32 month;
    u32 day;
    u32 week;
} UnkDate_02071c70;

typedef struct {
    u32 hour;
    u32 minute;
    u32 second;
} UnkTime_02071c70;

extern char data_0210c248[];
extern char data_0210c250[];
extern char data_0210c258[];
extern char data_0210c260[];
extern char data_0210c26c[];
extern char data_0210c288[];

void func_020d5174(void *dst, s32 v, u32 n);
void func_020d5208(const void *src, void *dst, u32 n);
s32 func_020d683c(char *dst, u32 n, const char *fmt, ...);
s32 func_020d680c(char *dst, const char *fmt, ...);
void func_020d86f4(void);
void func_020d8564(void *p);
void func_020d8578(void *p);
BOOL func_020d8b64(void *date, void *time);
u32 func_020d83fc(void);
void func_020d8410(u32 e);
u8 *func_020b5b8c(void);
u8 *func_020b5bc0(void *p);
void func_020d74f4(void *p, u32 n);
u8 func_0206ef0c(void);
void func_0206ef2c(char *p);

BOOL func_02071c70(char *out, UnkStruct_02071c70_In *in) {
    UnkOwner_02071c70 owner;
    UnkDate_02071c70 date;
    UnkTime_02071c70 time;
    u8 buf[8];
    u32 en;
    u8 *p;
    u8 *mac;
    u8 v;
    int i;

    func_020d5174(out, 0, 0x94);
    if (in->id != 0) {
        func_020d683c(out, 0xe, data_0210c248, in->id);
    } else {
        func_020d683c(out, 0xe, data_0210c248, in->altId);
    }
    func_020d683c(out + 0xe, 7, data_0210c250, in->num);
    if (*(u8 *)0x02fffe0c == 0) {
        func_020d86f4();
    }
    func_020d5208((void *)0x02fffe0c, out + 0x15, 4);
    if (*(u8 *)0x02fffe10 == 0) {
        func_020d86f4();
    }
    func_020d5208((void *)0x02fffe10, out + 0x1a, 2);
    mac = buf + 2;
    out[0x1d] = '0';
    func_020d8564(mac);
    for (i = 0; i < 6; i++) {
        func_020d680c(out + 0x1f + i * 2, data_0210c258, mac[i]);
    }
    func_020d8578(&owner);
    if (owner.language >= 8) {
        owner.language = 1;
    }
    func_020d683c(out + 0x2c, 3, data_0210c258, owner.language);
    func_020d5208(owner.nick, out + 0x7e, 0x14);
    func_020d683c(out + 0x2f, 5, data_0210c260, owner.month, owner.day);
    if (func_020d8b64(&date, &time)) {
        return FALSE;
    }
    func_020d683c(out + 0x34, 0xd, data_0210c26c, date.year, date.month, date.day, time.hour, time.minute, time.second);
    en = func_020d83fc();
    p = func_020b5b8c();
    func_020d74f4(p, 6);
    if (p == 0) {
        func_020d8410(en);
        return FALSE;
    }
    for (i = 0; i < 6; i++) {
        func_020d680c(out + 0x41 + i * 2, data_0210c258, p[i]);
    }
    v = func_0206ef0c();
    if (v == 0xff || v > 0x63) {
        v = 0x63;
    }
    func_020d683c(out + 0x6f, 0xe, data_0210c288, v);
    p = func_020b5bc0(buf);
    func_020d74f4(p, 0x20);
    if (p == 0) {
        func_020d8410(en);
        return FALSE;
    }
    func_020d5208(p, out + 0x4e, 0x20);
    func_0206ef2c(out + 0x72);
    func_020d8410(en);
    return TRUE;
}

#pragma thumb reset
