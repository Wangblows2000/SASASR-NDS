#include <nitro/types.h>

#pragma thumb on

extern char data_02111470[];
extern char data_02111474[];

int func_020a97a0(void *p, void *c, int a2, void *v);
void func_020d680c(char *dst, const char *fmt, ...);
int func_020a59ac(void *p, void *c, const char *s);
int func_020a97dc(void *p, void *c, const char *data, s32 len);

int func_020aba20(void *p, void *v, void *c, s32 n, const char *data) {
    char buf[0x20];
    int ret;
    if (data == 0) {
        data = data_02111470;
    }
    ret = func_020a97a0(p, c, 0xc9, v);
    if (ret != 0) {
        return ret;
    }
    func_020d680c(buf, data_02111474, 1, n);
    ret = func_020a59ac(p, c, buf);
    if (ret != 0) {
        return ret;
    }
    ret = func_020a97dc(p, c, data, -1);
    if (ret != 0) {
        return ret;
    }
    return 0;
}

#pragma thumb reset
