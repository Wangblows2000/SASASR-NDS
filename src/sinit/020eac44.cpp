// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x0210443c-0x02104480
// bss: 0x021149d0-0x021149e8
#include <sinit/hash.hpp>

#pragma thumb on
extern "C" {

Hash data_021149e0("FogColour");
Hash data_021149dc("FogOffset");
Hash data_021149d8("FogSlope");
Hash data_021149d4("FogEnabled");
Hash data_021149d0("BackgroundColour");

u32 data_021149e4; /* used by the functions of this TU */
}
