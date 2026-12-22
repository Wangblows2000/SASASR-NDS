// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02103e60-0x02103eec
#include <sinit/hash.hpp>

#pragma thumb on

/* Type name string, then the two header words of the vtable that follows it. */
template <int N> struct NameAndVtHeader {
    char name[N];
    s32 offsetToTop;
    u32 rtti;
};

extern "C" {
void func_0200ed9c(void);
void func_0200edc4(void);
void func_0200ee6c(void);
void func_0200ed90(void);
void func_0200ee70(void);
void func_0200e7cc(void);
void func_0200e7c8(void);
void func_0200e7c4(void);
void func_0200e7c0(void);
void func_0200e7bc(void);
void func_0200edf4(void);
void func_0200edf8(void);
void func_0200e7b0(void);
void func_0200edf0(void);
void func_0200ef70(void);

extern const Hash data_02103e60;
extern const Hash data_02103e64;
extern const Hash data_02103e68;
extern const Hash data_02103e6c;

NameAndVtHeader<8> data_02103e70 = { "Debris", 0, 0 };
const Hash data_02103e6c("Type");
const Hash data_02103e68("Destructible");
const Hash data_02103e64("ClampToGround");
const Hash data_02103e60("Cone");
VFunc data_02103e80[] = { /* vtable */
    func_0200ed9c,
    func_0200edc4,
    func_0200ee6c,
    func_0200ed90,
    func_0200ee70,
    func_0200e7cc,
    func_0200e7c8,
    func_0200e7c4,
    func_0200e7c0,
    func_0200e7bc,
    func_0200edf4,
    func_0200edf8,
    func_0200e7b0,
    func_0200edf0,
    func_0200ef70,
};
}
