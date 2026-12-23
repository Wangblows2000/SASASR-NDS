#ifndef LIBS_RUNTIME_FP_F_CMP_H
#define LIBS_RUNTIME_FP_F_CMP_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void _dgr(void);
void _dleq(void);
void _dls(void);
void _deq(void);
void _dneq(void);
void _fgeq(void);
void _fgr(void);
void _fleq(void);
void _fls(void);
void _feq(void);
void _fneq(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_RUNTIME_FP_F_CMP_H */
