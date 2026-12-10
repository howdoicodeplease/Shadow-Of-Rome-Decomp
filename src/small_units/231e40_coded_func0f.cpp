// coded_func0f  0x231e40  (208 B)  from em_controller.cpp
// Group 1 uses team_battle_reader_get(g,1), group 2 the global player.  Accepts
// a non-null character with mBe_flag bit 3 clear, mCondition bit 53 set and
// motion 186.  The goto ret0 form reproduces retail branch senses; the mask
// is 0x0020000000000000.  Verified byte-exact.

#include "include/recovered_types.h"

class classWORK_CORE;

extern unsigned char DAT_0055f830;
extern classPLAYER *DAT_004e6e60;
extern "C" int Emc_env_char_group_get__FP14classWORK_CORE(classWORK_CORE *);
extern "C" void *team_battle_reader_get__14classCOLOSSEUMFi(void *, int);
extern "C" unsigned int motion_no_get(classMOTION_SPLINE *, unsigned int);

extern "C" int coded_func0f__FP18classEM_CONTROLLERiiii(classEM_CONTROLLER *c,
                                                          int a1, int a2, int a3, int a4)
{
    classCHARACTER *ch = 0;
    switch (Emc_env_char_group_get__FP14classWORK_CORE(
        *(classWORK_CORE **)((char *)c + 0x640))) {
    case 1:
        ch = (classCHARACTER *)team_battle_reader_get__14classCOLOSSEUMFi(
            (void *)&DAT_0055f830, 1);
        break;
    case 2:
        ch = (classCHARACTER *)DAT_004e6e60;
        break;
    }
    if (ch == 0)
        return 0;
    if ((ch->mBe_flag & 8) != 0)
        goto ret0;
    if ((ch->mCondition & 0x0020000000000000ULL) == 0)
        goto ret0;
    if ((motion_no_get(ch->mpMotion_spline, 0) & 0xff) != 186)
        goto ret0;
    return 1;
ret0:
    return 0;
}
