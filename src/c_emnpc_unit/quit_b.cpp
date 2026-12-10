#ifndef QUIT_B
#define QUIT_B
#include "include/recovered_types.h"
void classEMNPC_UNIT::emnpc_unit_quit()
{
    *(unsigned int*)&mRno0 = 2;
    if ((mEm_controller.mCtrl_env_type != 1)) {
        mBe_flag = 8;
    }
    else {
        *(unsigned int*)((char *)mEm_controller.mpCtrl_env_class + 2560) = 0;
    asm("nop");   // pad
    }
}
#endif
