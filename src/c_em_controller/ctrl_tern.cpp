#ifndef CTRL_TERN
#define CTRL_TERN
#include "include/recovered_types.h"
void classEM_CONTROLLER::ctrl_env_set(int p0, classWORK_CORE* p1)
{
    mCtrl_env_type = p0;
    mpCtrl_env_class = p1;
    mCtrl_env_chg_flag = 1;
    mController_move_flag = (mCtrl_env_type == 1) ? 0 : 1;
    asm("nop");   // pad
}
#endif
