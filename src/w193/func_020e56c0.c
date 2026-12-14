#include <nitro/types.h>

#pragma thumb on

double func_020e68a0(double x, int *eptr);
double func_020e6920(double x, int e);

double func_020e56c0(double x, int n) {
    int e;
    double m = func_020e68a0(x, &e);

    e += n;
    return func_020e6920(m, e);
}

#pragma thumb reset
