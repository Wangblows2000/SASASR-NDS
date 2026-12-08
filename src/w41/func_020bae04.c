#include <nitro/types.h>

#pragma thumb on

s32 func_020b9374(u8 *p, u32 len, u8 *ip, s32 proto);
void func_020ba7ac(u8 *ip, u8 *tcp, u32 len);
void func_020ba834(u8 *ip, u8 *tcp, u32 len);
void func_020ba9cc(u8 *ip, u8 *tcp, u32 len);
void func_020bad58(u8 *ip, u8 *tcp, u32 len);
void func_020bade0(u8 *ip, u8 *tcp);
void func_020ba628(u8 *ip, u8 *tcp, u32 len);

void func_020bae04(u8 *ip, u8 *tcp, u32 len) {
    u8 fl;
    if (len < 20) return;
    if ((tcp[12] & 0xf0) < 0x50) return;
    if (len < ((u32)(tcp[12] & 0xf0) >> 2)) return;
    if (func_020b9374(tcp, len, ip, 6) != 0) return;
    len -= (u32)(tcp[12] & 0xf0) >> 2;
    fl = tcp[13];
    switch (fl & 0x17) {
    case 2:
        if (fl & 0x28) return;
        func_020ba7ac(ip, tcp, len);
        return;
    case 0x12:
        if (fl & 0x28) return;
        func_020ba834(ip, tcp, len);
        return;
    case 0x10:
    case 0x11:
        func_020ba9cc(ip, tcp, len);
        return;
    case 1:
        func_020bad58(ip, tcp, len);
        return;
    default:
        if (fl & 4) {
            func_020bade0(ip, tcp);
            return;
        }
        func_020ba628(ip, tcp, len);
        return;
    }
}

#pragma thumb reset
