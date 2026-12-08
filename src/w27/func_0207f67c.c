#include <nitro/types.h>

#pragma thumb on

extern void *data_021202b8;
BOOL func_0208cc0c(s32 a);
void func_0208e418(s32 a, s32 b);
void func_0208ca5c(s32 a);
void func_0207cad0(void);
void func_0207c950(void);
void func_0207f24c(void *p);
void func_0207f208(void);
void func_0208896c(void);
void func_0207f1ac(void);

void func_0207f67c(void) {
    if (func_0208cc0c(1)) {
        return;
    }
    if (func_0208cc0c(0)) {
        return;
    }
    func_0208e418(0, 0);
    func_0208e418(1, 0);
    func_0208ca5c(1);
    func_0208ca5c(0);
    func_0207cad0();
    func_0207c950();
    func_0207f24c(data_021202b8);
    func_0207f208();
    func_0208896c();
    func_0207f1ac();
}

#pragma thumb reset
