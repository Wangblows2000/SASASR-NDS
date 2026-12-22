// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02106d80-0x02106de4
#include <sinit/hash.hpp>

#pragma thumb on

/* Type name string, then the two header words of the vtable that follows it. */
template <int N> struct NameAndVtHeader {
    char name[N];
    s32 offsetToTop;
    u32 rtti;
};

extern "C" {
void func_0203226c(void);
void func_02032278(void);
void func_02032234(void);
void func_020321ec(void);
void func_02032238(void);
void func_0200e7cc(void);
void func_0200e7c8(void);
void func_0200e7c4(void);
void func_0200e7c0(void);
void func_0200e7bc(void);
void func_0200e7b8(void);
void func_02032200(void);
void func_0200e7b0(void);
void func_02032218(void);
void func_0200ef70(void);

extern const Hash data_02106d80;

NameAndVtHeader<16> data_02106d84 = { "ReplayCamera", 0, 0 };
const Hash data_02106d80("IntroCam");
VFunc data_02106d9c[] = { /* vtable */
    func_0203226c,
    func_02032278,
    func_02032234,
    func_020321ec,
    func_02032238,
    func_0200e7cc,
    func_0200e7c8,
    func_0200e7c4,
    func_0200e7c0,
    func_0200e7bc,
    func_0200e7b8,
    func_02032200,
    func_0200e7b0,
    func_02032218,
    func_0200ef70,
};
}
