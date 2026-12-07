#include <nitro/types.h>
typedef struct { u32 v; } UnkHash;
typedef struct { u8 pad0[0x44]; u32 f44; } UnkStruct_02018300_m;
typedef struct {
    u8 pad0[0x40];
    UnkStruct_02018300_m *f40;
    u8 pad44[0xc];
    u8 f50[0x14];
    u16 h64;
} UnkStruct_02018300;
extern char data_02104750[];
extern char data_0210475c[];
extern void *data_02115168;
extern void *data_027e0188;
void func_0200ef1c(UnkStruct_02018300 *p);
char *func_020dac5c(char *d, const char *s);
char *func_020dad80(char *d, const char *s);
const char *func_0203b3e8(void *p);
u32 func_0203b000(UnkHash *h, const char *s);
void func_0200efb4(UnkStruct_02018300 *p, UnkHash h, const char *s, int n);
void func_02039b7c(void *a, UnkStruct_02018300_m *m, int n);
void func_0200d298(void *a, int n, UnkStruct_02018300 *p, const char *s);

#pragma thumb on
BOOL func_02018300(UnkStruct_02018300 *p) {
    UnkHash h;
    char buf[0x40];
    func_0200ef1c(p);
    func_020dac5c(buf, data_02104750);
    func_020dad80(buf, func_0203b3e8(data_02115168));
    h.v = func_0203b000(&h, data_0210475c);
    func_0200efb4(p, h, buf, 1);
    func_02039b7c(data_027e0188, p->f40, 1);
    p->f40->f44 = 0x800;
    p->h64 = 0;
    func_0200d298(p->f50, 5, p, data_02104750);
    return TRUE;
}
#pragma thumb reset
