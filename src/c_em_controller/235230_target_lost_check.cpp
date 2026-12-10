// Recovered from c_em_controller.cpp: target_lost_check at 0x235230, 304 bytes.
// classEM_CONTROLLER::target_lost_check

#ifndef RECOVERED_TARGET_LOST_CHECK_CPP
#define RECOVERED_TARGET_LOST_CHECK_CPP

// classEM_CONTROLLER::target_lost_check  0x235230  (304 bytes)
// While a target is locked, shifts the lost-history bits and records a lost
// frame (character targets out of sight), else checks whether a hidden
// target is back in sight; then runs the other target-lost checks.

class classOBJ_MODEL {
public:
    unsigned char _pad_0;
    unsigned char mObj_type;        // +0x1
    unsigned char _pad_2[0x450 - 2];
    unsigned char mGroup;           // +0x450
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x658];
    signed char mLost_mask;         // +0x658
    unsigned char mLost_flag;       // +0x659
    unsigned char _pad_65a[0x672 - 0x65a];
    signed char mLost_bit;          // +0x672
    unsigned char _pad_673[0x69c - 0x673];
    classOBJ_MODEL *mpCharacter_target; // +0x69c
    unsigned char _pad_6a0[0x708 - 0x6a0];
    unsigned short mTarget_lock_flag; // +0x708
    void target_lost_check();
};

int Emc_env_character_target_lost_check(classEM_CONTROLLER *pCtrl);
int Emc_env_character_target_in_sight_check(classEM_CONTROLLER *pCtrl);
void Emc_env_wep_target_lost_check(classEM_CONTROLLER *pCtrl);
void Emc_env_carry_wep_target_lost_check(classEM_CONTROLLER *pCtrl);
void Emc_env_damage_target_lost_check(classEM_CONTROLLER *pCtrl);
void Emc_env_touch_target_lost_check(classEM_CONTROLLER *pCtrl);
void Emc_env_call_target_lost_check(classEM_CONTROLLER *pCtrl);
void Emc_env_om_target_lost_check(classEM_CONTROLLER *pCtrl);
void Emc_env_sight_target_lost_check(classEM_CONTROLLER *pCtrl);

void classEM_CONTROLLER::target_lost_check()
{
    int lost_cancel;

    if (mTarget_lock_flag & 1) {
        if (mpCharacter_target) {
            mLost_bit = mLost_bit << 1;
            switch (mpCharacter_target->mObj_type) {
            case 0:
            case 2:
            case 1:
                lost_cancel = 0;
                break;
            default:
                lost_cancel = 1;
                break;
            }
            if (!(mLost_mask & (int)(1 << mpCharacter_target->mGroup)) && !lost_cancel) {
                if (Emc_env_character_target_lost_check(this))
                    mLost_bit |= 1;
                if (mLost_bit & 0x3f)
                    mLost_flag = 1;
            } else {
                if (Emc_env_character_target_in_sight_check(this))
                    mLost_flag = 1;
            }
        } else {
            mLost_bit = 0;
        }
    }
    Emc_env_wep_target_lost_check(this);
    Emc_env_carry_wep_target_lost_check(this);
    Emc_env_damage_target_lost_check(this);
    Emc_env_touch_target_lost_check(this);
    Emc_env_call_target_lost_check(this);
    Emc_env_om_target_lost_check(this);
    Emc_env_sight_target_lost_check(this);
}

#endif
