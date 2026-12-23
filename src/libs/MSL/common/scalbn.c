#include <nitro/types.h>
#include "libs/MSL/common/scalbn.h"
#include "libs/MSL/math/s_frexp.h"
#include "libs/MSL/math/s_ldexp.h"

#pragma thumb on

double scalbn(double x, int n) {
    int e;
    double m = frexp(x, &e);

    e += n;
    return ldexp(m, e);
}

#pragma thumb reset
