#include <nitro/types.h>

#pragma thumb on

char *SBServerGetStringValue(void *c, const char *key, char *def);
double atof(const char *s);

double SBServerGetFloatValue(void *c, const char *key, double def) {
    char *s = SBServerGetStringValue(c, key, NULL);
    if (s != NULL) {
        def = atof(s);
    }
    return def;
}

#pragma thumb reset
