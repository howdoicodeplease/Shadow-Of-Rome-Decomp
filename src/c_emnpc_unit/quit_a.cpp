#ifndef QUIT_A
#define QUIT_A
#include "include/recovered_types.h"
void classEMNPC_UNIT::emnpc_unit_quit()
{
    *(unsigned int*)&mRno0 = 2;
    if ((mEm_controller.mCtrl_env_type == 1)) {
        *(unsigned int*)((char *)mEm_controller.mpCtrl_env_class + 2560) = 0;
        return;
    }
    mBe_flag = 8;
    asm("nop");   // pad
}
#endif
