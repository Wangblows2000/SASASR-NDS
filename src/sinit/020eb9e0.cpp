// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02107844-0x021078b8
// bss: 0x02114ee4-0x02114f18
#include <sinit/hash.hpp>

#pragma thumb on
extern "C" {

Hash data_02114f10("Effect");
Hash data_02114f0c("StickyTrack");
Hash data_02114f08("GreenZone");
Hash data_02114f04("YellowZone");
Hash data_02114f00("RedZone");
Hash data_02114efc("OrderedZone");
Hash data_02114ef8("RandomZone");
Hash data_02114ef4("NoZone");
Hash data_02114ef0("P1Start");
Hash data_02114eec("P2Start");
Hash data_02114ee8("P3Start");
Hash data_02114ee4("P4Start");

u32 data_02114f14; /* used by the functions of this TU */
}
