// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w17/obj57.h"

#pragma thumb on

extern "C" {
extern char data_02109ba4[];
extern char data_02109bd0[];
extern char data_02109bfc[];
extern char data_02109c28[];
extern char data_02109c30[];
extern char data_02109c34[];
extern char data_02109c38[];
extern char data_02109c3c[];
extern char data_02109c40[];
extern char data_02109c44[];
extern char data_02109c48[];
extern char data_02109c4c[];
extern char data_02109c50[];
extern char data_02109c54[];
extern char data_02109c58[];
extern char data_02109c5c[];
extern char data_02109c60[];

void func_02028d7c(const char *fmt, ...);
s32 func_0205990c(void *e);
s32 func_02058a54(void *e);

s32 func_0205a044(UnkObj_w17 *o) {
    func_02028d7c(data_02109ba4);
    func_02028d7c(data_02109bd0);
    func_02028d7c(data_02109bfc);
    o->set[4].cur = -1;
    func_02028d7c(data_02109c28);
    while (PtrSet_w17_Next(&o->set[4], &o->set[4].cur)) {
        switch (func_0205990c(PtrSet_w17_Get(&o->set[4]))) {
        case 1:
            func_02028d7c(data_02109c30);
            break;
        case 10:
            func_02028d7c(data_02109c34);
            break;
        case 0:
            func_02028d7c(data_02109c38);
            break;
        case 8:
            func_02028d7c(data_02109c3c);
            break;
        case 7:
            func_02028d7c(data_02109c40);
            break;
        case 9:
            func_02028d7c(data_02109c44);
            break;
        case 4:
            func_02028d7c(data_02109c48);
            break;
        case 3:
            func_02028d7c(data_02109c4c);
            break;
        case 2:
            func_02028d7c(data_02109c50);
            break;
        case 6:
            func_02028d7c(data_02109c54);
            break;
        case 5:
            break;
        }
        func_02028d7c(data_02109c58);
    }
    func_02028d7c(data_02109c5c);
    func_02028d7c(data_02109c60);
    o->set[0].cur = -1;
    while (PtrSet_w17_Next(&o->set[0], &o->set[0].cur)) {
        switch (func_02058a54(PtrSet_w17_Get(&o->set[0]))) {
        case 1:
            func_02028d7c(data_02109c30);
            break;
        case 0:
            func_02028d7c(data_02109c38);
            break;
        case 6:
            func_02028d7c(data_02109c3c);
            break;
        case 4:
            func_02028d7c(data_02109c48);
            break;
        case 2:
            func_02028d7c(data_02109c50);
            break;
        case 5:
            func_02028d7c(data_02109c54);
            break;
        case 3:
            break;
        }
        func_02028d7c(data_02109c58);
    }
    func_02028d7c(data_02109c5c);
    return 0;
}
}

#pragma thumb reset
