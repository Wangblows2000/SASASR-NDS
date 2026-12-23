#include <nitro/types.h>
typedef struct {
    s32 a;
    s32 b;
} UnkVar_0206cb24;
typedef struct {
    s32 n;
    u32 f4;
    UnkVar_0206cb24 *e;
} UnkTab_0206cb24;
typedef struct {
    u32 a;
    s32 type;
} UnkVal_0206cb24;
extern char data_0210c008[];
extern char data_0210c010[];
extern char data_0210c014[];
void ScriptVm_Print(void *o, const char *s);
void ScriptVm_PrintVariant(void *o, UnkVar_0206cb24 *v);
#pragma thumb on
void ScriptArrayType_Print(void *self, void *out, UnkVal_0206cb24 v) {
    UnkTab_0206cb24 *t = (UnkTab_0206cb24 *)v.a;
    s32 i;
    ScriptVm_Print(out, data_0210c008);
    for (i = 0; i < t->n; i++) {
        if (i > 0) {
            ScriptVm_Print(out, data_0210c010);
        }
        ScriptVm_PrintVariant(out, &t->e[i]);
    }
    ScriptVm_Print(out, data_0210c014);
}
#pragma thumb reset
