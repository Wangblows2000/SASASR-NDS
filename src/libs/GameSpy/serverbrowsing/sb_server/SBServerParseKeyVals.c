#include <nitro/types.h>

#pragma thumb on

extern char data_02113610[];
char *mytok(char *s, s32 delim);
BOOL CheckValidKey(const char *s);
BOOL qr2_internal_is_master_only_key(const char *s);
void SBServerAddKeyValue(void *c, const char *key, const char *val);

void SBServerParseKeyVals(void *c, char *s) {
    char *k;
    char *v;
    for (k = mytok(s + 1, '\\'); k != 0; k = mytok(0, '\\')) {
        v = mytok(0, '\\');
        if (v == 0) {
            v = data_02113610;
        }
        if (CheckValidKey(k) && !qr2_internal_is_master_only_key(k)) {
            SBServerAddKeyValue(c, k, v);
        }
    }
}

#pragma thumb reset
