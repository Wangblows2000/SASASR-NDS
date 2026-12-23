#include <nitro/types.h>
#include "w189/cblist.h"

#pragma thumb on
void PMi_ExecuteList(CbNode_w189 *n)
{
    while (n != NULL) {
        n->fn(n->arg);
        n = n->next;
    }
}
#pragma thumb reset
