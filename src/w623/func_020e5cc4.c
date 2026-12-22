#include <nitro/types.h>

#pragma thumb on

#define HIW(d) (*(1 + (s32 *)&(d)))
#define LOW(d) (*(u32 *)&(d))

#define BIG 1.0e300
#define SMALL 1.0e-300

extern int data_0212ce24;               /* errno */
extern const float data_02113e00;       /* NaN */
extern const double data_02102f98[2];   /* log2 of the pivots, high part */
extern const double data_02102fa8[2];   /* pivots: 1.0, 1.5 */
extern const double data_02102fb8[2];   /* log2 of the pivots, low part */

double func_020e6888(double x);         /* absolute value */
double func_020e844c(double x);         /* square root */
double func_020e56c0(double x, int n);  /* x * 2^n */

/* x to the power y: 2^(y * log2|x|), with log2 kept as a high/low pair. */
double func_020e5cc4(double x, double y) {
    double z;
    double ax;
    double ph;
    double yh;
    double lh;
    double t;
    double sh;
    double th;
    double ll, pl, r, s, sl, tl, u, v, w, s2, zh, zl;
    s32 i, j, k, n;
    s32 parity;
    s32 hx, hy, ix, iy;
    u32 lx, ly;

    hx = HIW(x);
    lx = LOW(x);
    hy = HIW(y);
    ly = LOW(y);
    ix = hx & 0x7fffffff;
    iy = hy & 0x7fffffff;

    if ((iy | ly) == 0) return 1.0;
    if (ix > 0x7ff00000 || (ix == 0x7ff00000 && lx != 0) || iy > 0x7ff00000 || (iy == 0x7ff00000 && ly != 0)) {
        return x + y;
    }

    /* parity: 0 = y not an integer, 1 = odd, 2 = even */
    parity = 0;
    if (hx < 0) {
        if (iy >= 0x43400000) {
            parity = 2;
        } else if (iy >= 0x3ff00000) {
            k = (iy >> 20) - 0x3ff;
            if (k > 20) {
                j = ly >> (52 - k);
                if ((j << (52 - k)) == ly) parity = 2 - (j & 1);
            } else if (ly == 0) {
                j = iy >> (20 - k);
                if ((j << (20 - k)) == iy) parity = 2 - (j & 1);
            }
        }
    }

    if (ly == 0) {
        if (iy == 0x7ff00000) {
            if (((ix - 0x3ff00000) | lx) == 0) return y - y;
            if (ix >= 0x3ff00000) {
                if (hy >= 0) return y;
                return 0.0;
            }
            if (hy < 0) return -y;
            return 0.0;
        }
        if (iy == 0x3ff00000) {
            if (hy < 0) return 1.0 / x;
            return x;
        }
        if (hy == 0x40000000) return x * x;
        if (hy == 0x3fe00000) {
            if (hx >= 0) return func_020e844c(x);
        }
    }

    ax = func_020e6888(x);
    if (lx == 0) {
        if (ix == 0x7ff00000 || ix == 0 || ix == 0x3ff00000) {
            z = ax;
            if (hy < 0) z = 1.0 / z;
            if (hx < 0) {
                if (((ix - 0x3ff00000) | parity) == 0) {
                    z = (z - z) / (z - z);
                } else if (parity == 1) {
                    z = -z;
                }
            }
            return z;
        }
    }

    if ((((hx >> 31) + 1) | parity) == 0) {
        data_0212ce24 = 0x21;
        return data_02113e00;
    }

    if (iy > 0x41e00000) {
        if (iy > 0x43f00000) {
            if (ix <= 0x3fefffff) {
                if (hy < 0) return BIG * BIG;
                return SMALL * SMALL;
            }
            if (ix >= 0x3ff00000) {
                if (hy > 0) return BIG * BIG;
                return SMALL * SMALL;
            }
        }
        if (ix < 0x3fefffff) {
            if (hy < 0) return BIG * BIG;
            return SMALL * SMALL;
        }
        if (ix > 0x3ff00000) {
            if (hy > 0) return BIG * BIG;
            return SMALL * SMALL;
        }
        t = x - 1.0;
        w = (t * t) * (0.5 - t * (0.3333333333333333 - 0.25 * t));
        u = 1.4426950216293335 * t;
        v = 1.9259629911266175e-08 * t - 1.4426950408889634 * w;
        lh = u + v;
        LOW(lh) = 0;
        ll = v - (lh - u);
    } else {
        n = 0;
        if (ix < 0x00100000) {
            ax *= 9007199254740992.0;
            n -= 53;
            ix = HIW(ax);
        }
        n += (ix >> 20) - 0x3ff;
        j = ix & 0x000fffff;
        ix = j | 0x3ff00000;
        if (j <= 0x3988e) {
            k = 0;
        } else if (j < 0xbb67a) {
            k = 1;
        } else {
            k = 0;
            n += 1;
            ix -= 0x00100000;
        }
        HIW(ax) = ix;

        /* s = (ax - pivot) / (ax + pivot), split as sh + sl */
        u = ax - data_02102fa8[k];
        v = 1.0 / (ax + data_02102fa8[k]);
        s = u * v;
        sh = s;
        LOW(sh) = 0;
        th = 0.0;
        HIW(th) = ((ix >> 1) | 0x20000000) + 0x00080000 + (k << 18);
        tl = ax - (th - data_02102fa8[k]);
        sl = v * ((u - sh * th) - sh * tl);
        s2 = s * s;
        r = s2 * s2 * (0.5999999999999946 + s2 * (0.4285714285785502 + s2 * (0.33333332981837743 + s2 * (0.272728123808534 + s2 * (0.23066074577556175 + s2 * 0.20697501780033842)))));
        r += sl * (sh + s);
        s2 = sh * sh;
        th = 3.0 + s2 + r;
        LOW(th) = 0;
        tl = r - ((th - 3.0) - s2);
        u = sh * th;
        v = sl * th + tl * s;
        ph = u + v;
        LOW(ph) = 0;
        pl = v - (ph - u);
        zh = 0.9617967009544373 * ph;
        zl = data_02102fb8[k] + (-7.028461650952758e-09 * ph + pl * 0.9617966939259756);
        t = (double)n;
        lh = ((zh + zl) + data_02102f98[k]) + t;
        LOW(lh) = 0;
        ll = zl - (((lh - t) - data_02102f98[k]) - zh);
    }

    /* s is now the sign of the result: negative base with an odd exponent */
    s = 1.0;
    if ((((hx >> 31) + 1) | (parity - 1)) == 0) s = -1.0;

    /* (ph + pl) = y * (lh + ll) */
    yh = y;
    LOW(yh) = 0;
    pl = (y - yh) * lh + y * ll;
    ph = yh * lh;
    z = pl + ph;
    j = HIW(z);
    i = LOW(z);
    if (j >= 0x40900000) {
        if (((j - 0x40900000) | i) != 0) return s * BIG * BIG;
        if (pl + 8.008566259537294e-17 > z - ph) return s * BIG * BIG;
    } else if ((j & 0x7fffffff) >= 0x4090cc00) {
        if (((j - 0xc090cc00) | i) != 0) return s * SMALL * SMALL;
        if (pl <= z - ph) return s * SMALL * SMALL;
    }

    /* split off the integer part n, then evaluate 2^fraction */
    i = j & 0x7fffffff;
    k = (i >> 20) - 0x3ff;
    n = 0;
    if (i > 0x3fe00000) {
        n = j + (0x00100000 >> (k + 1));
        k = ((n & 0x7fffffff) >> 20) - 0x3ff;
        t = 0.0;
        HIW(t) = n & ~(0x000fffff >> k);
        n = ((n & 0x000fffff) | 0x00100000) >> (20 - k);
        if (j < 0) n = -n;
        ph -= t;
    }
    t = pl + ph;
    LOW(t) = 0;
    u = t * 0.693147182464599609375;
    r = 0.6931471805599453 * (pl - (t - ph));
    v = r + -1.904654299957768e-09 * t;
    z = u + v;
    w = v - (z - u);
    t = z * z;
    lh = z - t * (0.16666666666666602 + t * (-0.0027777777777015593 + t * (6.613756321437934e-05 + t * (-1.6533902205465252e-06 + t * 4.1381367970572385e-08))));
    r = (z * lh) / (lh - 2.0) - (w + z * w);
    z = 1.0 - (r - z);
    j = HIW(z);
    j += n << 20;
    if ((j >> 20) <= 0) {
        z = func_020e56c0(z, n);
    } else {
        HIW(z) += n << 20;
    }
    return s * z;
}

#pragma thumb reset
