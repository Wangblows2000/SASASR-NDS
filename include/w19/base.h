#ifndef W19_BASE_H
#define W19_BASE_H
/* Base of the object family around 0x02063218 (vtable UiObject_vtable).
 * Only the slots called directly are named; slot N = byte offset N*4. */
#include <nitro/types.h>

#ifdef __cplusplus
struct W19Base {
    virtual void b00(); virtual void b01(); virtual void b02(); virtual void b03();
    virtual void b04(); virtual void b05(); virtual void b06(); virtual void b07();
    virtual void b08(); virtual void b09(); virtual void b10(); virtual void b11();
    virtual void b12(); virtual void b13();
    virtual void Apply();    /* slot 14 (0x38) */
    virtual void Release();  /* slot 15 (0x3c) */
    virtual void b16();
    virtual void Detach();   /* slot 17 (0x44) */
    virtual void b18(); virtual void b19(); virtual void b20(); virtual void b21();
    virtual void b22(); virtual void b23(); virtual void b24(); virtual void b25();
    virtual void b26(); virtual void b27();
    virtual void Reset();    /* slot 28 (0x70) */
};

struct W19BaseRaw {
    void *vtbl;
};
#endif

#endif
