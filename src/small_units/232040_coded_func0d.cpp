// coded_func0d  0x232040  (204 B)  from em_controller.cpp
// Group 1/2 fetch team_battle_sub_get and team_battle_area_act_get with flag
// 1/0; both must be non-null.  Returns 1 when equal, 2 when different.
// The positive conjunction form is required for beqz-to-ret0 layout.
// Verified byte-exact.

#include "include/recovered_types.h"

class classWORK_CORE;

extern unsigned char DAT_0055f830;
extern classPLAYER *DAT_004e6e60;
extern "C" int Emc_env_char_group_get__FP14classWORK_CORE(classWORK_CORE *);
extern "C" void *team_battle_reader_get__14classCOLOSSEUMFi(void *, int);
extern "C" void *team_battle_sub_get__14classCOLOSSEUMFi(void *, int);
extern "C" void *team_battle_area_act_get__14classCOLOSSEUMFi(void *, int);
extern "C" unsigned int motion_no_get(classMOTION_SPLINE *, unsigned int);

extern "C" int coded_func0d__FP18classEM_CONTROLLERiiii(classEM_CONTROLLER *c,
                                                          int a1, int a2, int a3, int a4)
{
    void *sub = 0;
    void *act;
    switch (Emc_env_char_group_get__FP14classWORK_CORE(
        *(classWORK_CORE **)((char *)c + 0x640))) {
    case 1:
        sub = team_battle_sub_get__14classCOLOSSEUMFi((void *)&DAT_0055f830, 1);
        act = team_battle_area_act_get__14classCOLOSSEUMFi((void *)&DAT_0055f830, 1);
        break;
    case 2:
        sub = team_battle_sub_get__14classCOLOSSEUMFi((void *)&DAT_0055f830, 0);
        act = team_battle_area_act_get__14classCOLOSSEUMFi((void *)&DAT_0055f830, 0);
        break;
    }
    if (act != 0 && sub != 0)
        return (act == sub) ? 1 : 2;
    return 0;
}
