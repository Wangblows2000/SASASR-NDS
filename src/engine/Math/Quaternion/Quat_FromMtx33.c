#include <nitro/types.h>

typedef struct {
    fx32 _00, _01, _02;
    fx32 _10, _11, _12;
    fx32 _20, _21, _22;
} Mtx33_020378cc;

typedef struct {
    fx32 x, y, z, w;
} Quat_020378cc;

extern fx32 sQuatConstants[];

fx32 FX_Sqrt(fx32 v);
fx32 FX_Mul(fx32 a, fx32 b);
fx32 FX_Div(fx32 a, fx32 b);
void Quat_Normalize(Quat_020378cc *q);

#pragma thumb on

void Quat_FromMtx33(Quat_020378cc *q, const Mtx33_020378cc *m)
{
    fx32 s;

    if (m->_00 + 0x1000 + m->_11 + m->_22 > sQuatConstants[3]) {
        s = FX_Sqrt(m->_00 + 0x1000 + m->_11 + m->_22);
        q->w = FX_Mul(s, 0x800);
        s = FX_Div(0x800, s);
        q->x = FX_Mul(s, m->_12 - m->_21);
        q->y = FX_Mul(s, m->_20 - m->_02);
        q->z = FX_Mul(s, m->_01 - m->_10);
    } else if (m->_00 > m->_11 && m->_00 > m->_22) {
        s = FX_Sqrt(m->_00 + 0x1000 - m->_11 - m->_22);
        q->x = FX_Mul(s, 0x800);
        s = FX_Div(0x800, s);
        q->y = FX_Mul(s, m->_10 + m->_01);
        q->z = FX_Mul(s, m->_02 + m->_20);
        q->w = FX_Mul(s, m->_21 - m->_12);
    } else if (m->_11 > m->_22) {
        s = FX_Sqrt(m->_11 + 0x1000 - m->_00 - m->_22);
        q->y = FX_Mul(s, 0x800);
        s = FX_Div(0x800, s);
        q->x = FX_Mul(s, m->_10 + m->_01);
        q->z = FX_Mul(s, m->_21 + m->_12);
        q->w = FX_Mul(s, m->_02 - m->_20);
    } else {
        s = FX_Sqrt(m->_22 + 0x1000 - m->_00 - m->_11);
        q->z = FX_Mul(s, 0x800);
        s = FX_Div(0x800, s);
        q->x = FX_Mul(s, m->_02 + m->_20);
        q->y = FX_Mul(s, m->_21 + m->_12);
        q->w = FX_Mul(s, m->_01 - m->_10);
    }
    Quat_Normalize(q);
}

#pragma thumb reset
