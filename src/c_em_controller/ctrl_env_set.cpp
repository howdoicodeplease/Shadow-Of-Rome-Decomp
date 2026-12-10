#ifndef RECOVERED_C_EM_CONTROLLER_CTRL_ENV_SET_CPP
#define RECOVERED_C_EM_CONTROLLER_CTRL_ENV_SET_CPP

#include "include/recovered_types.h"

void classEM_CONTROLLER::ctrl_env_set(int p0, classWORK_CORE* p1)
{
    mCtrl_env_type = p0;
    mpCtrl_env_class = p1;
    mCtrl_env_chg_flag = 1;
    if ((mCtrl_env_type == 1)) {
        mController_move_flag = 0;
    }
    else {
        mController_move_flag = 1;
    }
}

#endif
