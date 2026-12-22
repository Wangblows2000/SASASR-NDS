/* String hash with a constructor: `const Hash kName("Name");` at file scope is
 * hashed at start-up from the TU's __sinit function. */
#ifndef SINIT_HASH_HPP
#define SINIT_HASH_HPP

#include <nitro/types.h>

class Hash;

extern "C" u32 func_0203b000(Hash *self, const char *s); /* hash of s */

class Hash {
public:
    u32 value;
    Hash(const char *s) { value = func_0203b000(this, s); }
};

typedef void (*VFunc)(void);

#endif
