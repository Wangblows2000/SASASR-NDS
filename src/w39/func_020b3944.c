#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020b3944 UnkStruct_020b3944;
typedef void (*Cb_020b3944)(UnkStruct_020b3944 *o, int ev, void *a, void *ud);
struct UnkStruct_020b3944 {
    u8 pad0[0x7c];
    char *buf;
    s32 len;
    u8 pad84[0x488 - 0x84];
    Cb_020b3944 cb;
    u8 pad48c[0x494 - 0x48c];
    void *ud;
};

extern const char *data_02113690;
extern void *data_02121b70;

u32 func_020e378c(const char *s);
int func_020e392c(const char *a, const char *b, u32 n);
void func_020b43cc(UnkStruct_020b3944 *o, char *s);
void func_020b3ed0(UnkStruct_020b3944 *o);

void func_020b3944(UnkStruct_020b3944 *o) {
    s32 len = o->len;
    if (len > 0) {
        const char *s = data_02113690;
        if (len > func_020e378c(s)) {
            const char *s2 = data_02113690;
            char *buf = o->buf;
            if (func_020e392c(buf, s2, func_020e378c(s2)) == 0) {
                func_020b43cc(o, buf + func_020e378c(s));
                o->cb(o, 5, data_02121b70, o->ud);
            }
        }
    }
    o->cb(o, 4, data_02121b70, o->ud);
    func_020b3ed0(o);
}

#pragma thumb reset
