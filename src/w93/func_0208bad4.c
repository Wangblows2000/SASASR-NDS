#include <nitro/types.h>
#include "w63/work.h"

void func_0208ba78(void);
void func_0208bd80(void);
void func_0208bdfc(void);
void func_0208be1c(void);
void func_0208bf34(void);
void func_0208bf58(void);
void func_0208c098(void);
void func_0208c0ac(void);
void func_020d4244(void);
BOOL func_0208b2fc(void);
void func_0208b890(void);
void func_0208b7dc(void);

#pragma thumb on
void func_0208bad4(void)
{
    u32 n;
    switch (data_02120388->fa90) {
    case 0:
        break;
    case 1:
        if (data_02120388->faac == 1) {
            data_02120388->faac = 0;
            func_0208ba78();
        } else if (data_02120388->faac == 2) {
            data_02120388->faac = 0;
            data_02120388->fa90 = 0x22;
        }
        break;
    case 2:
        func_0208bd80();
        break;
    case 3:
        func_0208bdfc();
        data_02120388->fa90 = 4;
        break;
    case 4:
        data_02120388->fa98++;
        func_0208be1c();
        break;
    case 5:
    case 6:
        func_0208be1c();
        break;
    case 7:
        func_0208bf34();
        break;
    case 8:
    case 9:
    case 10:
        func_0208bf58();
        break;
    case 11:
        func_0208c098();
        break;
    case 12:
    case 13:
    case 14:
    case 15:
        break;
    case 16:
        data_02120388->fa9c = 0;
        data_02120388->fa90 = 0x11;
        break;
    case 17:
        if (data_02120388->fa9c++ > 0x1e) {
            func_0208c0ac();
        }
        break;
    case 18:
        func_020d4244();
        data_02120388->fa9c = 0;
        data_02120388->fa90 = 0x16;
        break;
    case 19:
        if (data_02120388->fa9c++ > 0x1e && func_0208b2fc() == TRUE) {
            func_0208b890();
            data_02120388->fa90 = 0x14;
        }
        break;
    case 20:
        break;
    case 21:
        func_0208b7dc();
        data_02120388->fa9c = 0;
        data_02120388->fa90 = 0x16;
        break;
    case 22:
        if (data_02120388->fa9c++ > 0x1e && func_0208b2fc() == TRUE) {
            func_0208b890();
            data_02120388->fa90 = 0x17;
        }
        break;
    case 23:
        break;
    case 24:
        func_0208b7dc();
        data_02120388->fa9c = 0;
        data_02120388->fa90 = 0x19;
        break;
    case 25:
        if (data_02120388->fa9c++ > 0x1e && func_0208b2fc() == TRUE) {
            func_0208b890();
            data_02120388->fa90 = 0x1a;
        }
        break;
    case 26:
        break;
    case 27:
        func_0208b7dc();
        data_02120388->fa9c = 0;
        data_02120388->fa90 = 0x1c;
        break;
    case 28:
        if (data_02120388->fa9c++ > 0x1e) {
            if (func_0208b2fc() == TRUE) {
                func_0208b890();
                data_02120388->fa90 = 0x1d;
            } else {
                n = data_02120388->fa9c;
                if (n % 0x1e == 1 && n > 0x37) {
                    func_0208b7dc();
                }
            }
        }
        break;
    case 29:
        break;
    case 31:
        break;
    case 32:
        func_0208b7dc();
        data_02120388->fa9c = 0;
        data_02120388->fa90 = 0x21;
        break;
    case 33:
        if (data_02120388->fa9c++ > 0x1e && func_0208b2fc() == TRUE) {
            func_0208b890();
            data_02120388->fa90 = 0x22;
        }
        break;
    case 34:
        break;
    case 30:
        func_0208b7dc();
        break;
    }
}
#pragma thumb reset
