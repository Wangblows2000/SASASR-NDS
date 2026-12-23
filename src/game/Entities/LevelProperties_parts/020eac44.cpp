// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x0210443c-0x02104480
// bss: 0x021149d0-0x021149e8
#include <sinit/hash.hpp>

#pragma thumb on
extern "C" {

Hash kLevelPropFogColour("FogColour");
Hash kLevelPropFogOffset("FogOffset");
Hash kLevelPropFogSlope("FogSlope");
Hash kLevelPropFogEnabled("FogEnabled");
Hash kLevelPropBackgroundColour("BackgroundColour");

u32 sLevelPropertiesTypeHash; /* used by the functions of this TU */
}
