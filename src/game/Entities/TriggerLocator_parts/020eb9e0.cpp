// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02107844-0x021078b8
// bss: 0x02114ee4-0x02114f18
#include <sinit/hash.hpp>

#pragma thumb on
extern "C" {

Hash kTriggerHashEffect("Effect");
Hash kTriggerHashStickyTrack("StickyTrack");
Hash kTriggerHashGreenZone("GreenZone");
Hash kTriggerHashYellowZone("YellowZone");
Hash kTriggerHashRedZone("RedZone");
Hash kTriggerHashOrderedZone("OrderedZone");
Hash kTriggerHashRandomZone("RandomZone");
Hash kTriggerHashNoZone("NoZone");
Hash kTriggerHashP1Start("P1Start");
Hash kTriggerHashP2Start("P2Start");
Hash kTriggerHashP3Start("P3Start");
Hash kTriggerHashP4Start("P4Start");

u32 sTriggerLocatorTypeHash; /* used by the functions of this TU */
}
