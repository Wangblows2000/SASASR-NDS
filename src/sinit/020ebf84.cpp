// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
// data: 0x02109944-0x02109954
#include <sinit/fx_angle.hpp>

#pragma thumb on
struct Statics_020ebf84 {
    fx32 full, pi, two, degToRad;
};

extern "C" {
extern Statics_020ebf84 data_02109944;
Statics_020ebf84 data_02109944 = {
    FX_INT(360),
    FxFromFloat(3.14159265f),
    FX_INT(2),
    func_020cd8e8(func_020ce1a4(data_02109944.pi, data_02109944.two), data_02109944.full),
};
}
