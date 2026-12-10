// Recovered from c_em_controller.cpp: rescue_battle_ctrl at 0x232e00, 308 bytes.
// small thread: rescue_battle_ctrl (one static inline compare helper, needed for slt v0)

#ifndef RECOVERED_RESCUE_BATTLE_CTRL_CPP
#define RECOVERED_RESCUE_BATTLE_CTRL_CPP

// rescue_battle_ctrl  0x232e00  (308 bytes)  from em_controller.cpp
// Script op for the rescue battles (kinds 5 and 6): drop the lock on the
// player once the rescue count and rank allow it, or while the player is
// in the cage state.

class classWORK_CORE;
class classCHARACTER;

class classPLAYER {
public:
    unsigned char _pad_0[0x30];
    unsigned long long mCondition; // +0x30
};

class classCOLOSSEUM {
public:
    unsigned char _pad_0[0x25];
    signed char mBattle_kind; // +0x25
    int rescue_battle_cage_flag_get(void);
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x640];
    classWORK_CORE *mpCtrl_env_class; // +0x640
    unsigned char _pad_644[0x69c - 0x644];
    classCHARACTER *mpTarget[2]; // +0x69c
    void target_unlock(int no);
};

extern classCOLOSSEUM DAT_0055f830;
extern classPLAYER *DAT_004e6e60;
extern signed char DAT_004e7e97;
extern signed char DAT_004e7e9f;
extern signed char DAT_004e7ea0;

int Emc_env_target_char_group_get(classWORK_CORE *);
int Emc_env_pl_target_near_rank_get(classEM_CONTROLLER *);

// The rank test is a value compare (slt v0 / bne), which only an inline
// call reproduces; a plain compare branches on at.
static inline int rank_lower(int rank, int limit)
{
    return rank < limit;
}

int rescue_battle_ctrl(classEM_CONTROLLER *pCtrl, int, int, int, int)
{
    classCHARACTER *pChr;

    if (!((DAT_0055f830.mBattle_kind == 5) != 0 || (DAT_0055f830.mBattle_kind == 6) != 0))
        return 0;
    if (!(Emc_env_target_char_group_get(pCtrl->mpCtrl_env_class) & 1))
        return 0;
    if ((DAT_0055f830.mBattle_kind == 5) != 0 && !DAT_0055f830.rescue_battle_cage_flag_get())
        return 0;
    pChr = pCtrl->mpTarget[0];
    if (pChr && pChr == (classCHARACTER *)DAT_004e6e60) {
        if ((DAT_004e7e97 >= DAT_004e7ea0) != 0 && !rank_lower(Emc_env_pl_target_near_rank_get(pCtrl), DAT_004e7e9f)) {
            pCtrl->target_unlock(1);
            return 1;
        }
    }
    if (DAT_004e6e60->mCondition & 8) {
        pCtrl->target_unlock(1);
        return 1;
    }
    return 0;
}

#endif
