#include <nitro/types.h>

extern u8 gUiPackageManager[];
void UiPackageManager_ctor(void *self);

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_UiPackageManager_cpp(void)
{
    UiPackageManager_ctor(gUiPackageManager);
}
#pragma thumb reset
#pragma section init end
