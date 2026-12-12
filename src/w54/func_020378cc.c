#include <nitro/types.h>

typedef struct {
    fx32 _00, _01, _02;
    fx32 _10, _11, _12;
    fx32 _20, _21, _22;
} Mtx33_020378cc;

typedef struct {
    fx32 x, y, z, w;
} Quat_020378cc;

extern fx32 data_02107b24[];

fx32 func_020cd920(fx32 v);
fx32 func_020ce1a4(fx32 a, fx32 b);
fx32 func_020cd8e8(fx32 a, fx32 b);
void func_02037570(Quat_020378cc *q);

#pragma thumb on

void func_020378cc(Quat_020378cc *q, const Mtx33_020378cc *m)
{
    fx32 s;

    if (m->_00 + 0x1000 + m->_11 + m->_22 > data_02107b24[3]) {
        s = func_020cd920(m->_00 + 0x1000 + m->_11 + m->_22);
        q->w = func_020ce1a4(s, 0x800);
        s = func_020cd8e8(0x800, s);
        q->x = func_020ce1a4(s, m->_12 - m->_21);
        q->y = func_020ce1a4(s, m->_20 - m->_02);
        q->z = func_020ce1a4(s, m->_01 - m->_10);
    } else if (m->_00 > m->_11 && m->_00 > m->_22) {
        s = func_020cd920(m->_00 + 0x1000 - m->_11 - m->_22);
        q->x = func_020ce1a4(s, 0x800);
        s = func_020cd8e8(0x800, s);
        q->y = func_020ce1a4(s, m->_10 + m->_01);
        q->z = func_020ce1a4(s, m->_02 + m->_20);
        q->w = func_020ce1a4(s, m->_21 - m->_12);
    } else if (m->_11 > m->_22) {
        s = func_020cd920(m->_11 + 0x1000 - m->_00 - m->_22);
        q->y = func_020ce1a4(s, 0x800);
        s = func_020cd8e8(0x800, s);
        q->x = func_020ce1a4(s, m->_10 + m->_01);
        q->z = func_020ce1a4(s, m->_21 + m->_12);
        q->w = func_020ce1a4(s, m->_02 - m->_20);
    } else {
        s = func_020cd920(m->_22 + 0x1000 - m->_00 - m->_11);
        q->z = func_020ce1a4(s, 0x800);
        s = func_020cd8e8(0x800, s);
        q->x = func_020ce1a4(s, m->_02 + m->_20);
        q->y = func_020ce1a4(s, m->_21 + m->_12);
        q->w = func_020ce1a4(s, m->_01 - m->_10);
    }
    func_02037570(q);
}

#pragma thumb reset
