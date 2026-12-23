#include <nitro/types.h>

#pragma thumb on

double frexp(double x, int *eptr);
double ldexp(double x, int e);

double scalbn(double x, int n) {
    int e;
    double m = frexp(x, &e);

    e += n;
    return ldexp(m, e);
}

#pragma thumb reset
