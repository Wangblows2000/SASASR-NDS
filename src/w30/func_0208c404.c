// bss: 0x0212038c-0x02120390
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u8 pad4[0x84];
    u8 f88[0xe4 - 0x88];
    u16 fe4;
} UnkStruct_0212038c;

extern char data_0210e994[];
extern void func_020cb664(const char *s);
extern void func_020cc410(void *p);
extern void func_020cc2dc(void *p);
extern void func_020caf48(void *p);
extern void func_020d67dc(u16 v);
extern void func_0208d650(void *p);

UnkStruct_0212038c *data_0212038c = 0;

void func_0208c404(void) {
    func_020cb664(data_0210e994);
    func_020cc410(data_0212038c->f88);
    func_020cc2dc(data_0212038c->f88);
    func_020caf48(data_0212038c->f88);
    func_020d67dc(data_0212038c->fe4);
    data_0212038c->fe4 = 0;
    func_0208d650(data_0212038c);
    data_0212038c->f0 = 0;
    func_0208d650(&data_0212038c);
}

#pragma thumb reset
