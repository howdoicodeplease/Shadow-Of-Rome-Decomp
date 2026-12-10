// Recovered from c_em_controller.cpp: com_task_stop_dist_calc_sub at 0x233e30, 508 bytes.
// stop distance by type; x > 16 for retail's slti at

// classEM_CONTROLLER::com_task_stop_dist_calc_sub  0x233e30  (508 bytes)
// Stop distance for a move task: the base distance plus, by stop type, the
// controller's near/far reach, its own weapon reach or the target's weapon
// reach (types 17+ also mark the distance as fixed); unless the weapon
// reach was used, the body radius is added too.

#ifndef RECOVERED_COM_TASK_STOP_DIST_CALC_SUB_CPP
#define RECOVERED_COM_TASK_STOP_DIST_CALC_SUB_CPP

class classWORK_CORE;

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x65c];
    float mNear_dist;               // +0x65c
    float mFar_dist;                // +0x660
    unsigned char _pad_664[0xb64 - 0x664];
    classWORK_CORE **mppStop_target;    // +0xb64
    unsigned char _pad_b68[0xb7c - 0xb68];
    float mStop_dist_base;          // +0xb7c
    float mStop_dist;               // +0xb80
    unsigned char _pad_b84[4];
    signed char mStop_dist_type;    // +0xb88
    signed char mStop_dist_fix;     // +0xb89
    signed char mStop_dist_lock;    // +0xb8a

    void com_task_stop_dist_calc_sub();
};

float Emc_env_my_wep_distance_get(classEM_CONTROLLER *pCtrl, int parts);
float Emc_env_target_wep_distance_get(classWORK_CORE *pTarget, int parts);
float Emc_env_obj_rad_get(classEM_CONTROLLER *pCtrl);

void classEM_CONTROLLER::com_task_stop_dist_calc_sub()
{
    int adj_cancel;

    adj_cancel = 0;
    switch (mStop_dist_type) {
    case 0:
        break;
    case 1:
    case 17:
        if (!mStop_dist_lock)
            mStop_dist = mNear_dist + mStop_dist_base;
        break;
    case 2:
    case 18:
        if (!mStop_dist_lock)
            mStop_dist = mFar_dist + mStop_dist_base;
        break;
    case 5:
    case 21:
        if (!mStop_dist_lock)
            mStop_dist = mStop_dist_base + Emc_env_my_wep_distance_get(this, 0);
        adj_cancel = 1;
        break;
    case 6:
    case 22:
        if (!mStop_dist_lock)
            mStop_dist = mStop_dist_base + Emc_env_my_wep_distance_get(this, 1);
        adj_cancel = 1;
        break;
    case 7:
    case 23:
        if (!mStop_dist_lock && mppStop_target)
            mStop_dist = mStop_dist_base + Emc_env_target_wep_distance_get(*mppStop_target, 0);
        break;
    case 8:
    case 24:
        if (!mStop_dist_lock && mppStop_target)
            mStop_dist = mStop_dist_base + Emc_env_target_wep_distance_get(*mppStop_target, 1);
        break;
    default:
        adj_cancel = 1;
        break;
    }
    if (!adj_cancel)
        mStop_dist += Emc_env_obj_rad_get(this);
    if (mStop_dist_type > 16)
        mStop_dist_fix = 1;
}

#endif
