// Recovered from c_em_controller.cpp: battle_royal_ctrl at 0x232f40, 456 bytes.
// battle royal targeting; needs game_mode_check + free_target_check int inlines (sltiu/sltu tests)

// battle_royal_ctrl  0x232f40  (456 bytes)
// Battle-royal targeting for enemy controllers (game modes 1 and 4): locks
// onto a nearby character when free targeting is on, drops a target from the
// same group, and handles crowd-density "move away" requests.
// Returns 1 lock, 2 unlock, 3 move away, 4 target is the player, else 0.

#ifndef RECOVERED_BATTLE_ROYAL_CTRL_CPP
#define RECOVERED_BATTLE_ROYAL_CTRL_CPP

class classWORK_CORE;

class classCHARACTER {
public:
    unsigned char _pad_0[0x514];
    void *mpGroup;                  // +0x514
};

class classENEMY_MAN {
public:
    void pl_target_num_add(int);
    void density_away_pos_search(float *out, float *pos);
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x640];
    void *mpBody;                   // +0x640
    unsigned char _pad_644[0x659 - 0x644];
    unsigned char mLock;            // +0x659
    unsigned char _pad_65a[0x680 - 0x65a];
    short mLock_time;               // +0x680
    short mLock_timer;              // +0x682
    unsigned char _pad_684[0x69c - 0x684];
    classCHARACTER *mpTarget;       // +0x69c
    unsigned char _pad_6a0[0x6f0 - 0x6a0];
    float mAway_pos[4];             // +0x6f0
    float mAway_r;                  // +0x700
    unsigned short mTarget_flag;    // +0x704
    unsigned char _pad_706[2];
    unsigned short mTarget_flag2;   // +0x708
    unsigned char _pad_70a[0xba8 - 0x70a];
    unsigned char mba8;             // +0xba8
    unsigned char _pad_ba9;
    unsigned char mbaa;             // +0xbaa

    void target_unlock(int);
};

extern signed char DAT_0055f855;
extern classCHARACTER *DAT_004e6e60;
extern signed char DAT_004e7e9e;
extern classENEMY_MAN DAT_004e7ce0;
extern signed char DAT_004e7ea1;
extern float DAT_004e7ef0;

int Emc_env_target_char_group_get(classWORK_CORE *);
classCHARACTER *Emc_env_near_char_search(classEM_CONTROLLER *, int);
int Emc_env_away_req_flag_get(classEM_CONTROLLER *);
void Emc_env_pos_get(classEM_CONTROLLER *, float *);

// inlines: retail tests 0/1 results (xori/sltiu, sltu) instead of branching on the bytes
inline int game_mode_check(int mode) { return DAT_0055f855 == mode; }
inline int free_target_check() { return DAT_004e7e9e != 0; }

int battle_royal_ctrl(classEM_CONTROLLER *pCtrl, int, int, int, int)
{
    classCHARACTER *pChr;
    float my_pos[4];

    if (!game_mode_check(1) && !game_mode_check(4)) {
        return 0;
    }
    if (!(Emc_env_target_char_group_get((classWORK_CORE *)pCtrl->mpBody) & 1)) {
        return 0;
    }
    if (pCtrl->mpTarget != DAT_004e6e60 && free_target_check()
        && (pChr = Emc_env_near_char_search(pCtrl, 0)) != 0) {
        pCtrl->mTarget_flag |= 1;
        pCtrl->mTarget_flag2 |= 1;
        pCtrl->mpTarget = pChr;
        if (pCtrl->mTarget_flag2 & 1) {
            pCtrl->mLock_timer = pCtrl->mLock_time;
            pCtrl->mLock = 1;
        }
        DAT_004e7ce0.pl_target_num_add(1);
        pCtrl->mba8 = 2;
        pCtrl->mbaa = 88;
        return 1;
    }
    if (pCtrl->mpTarget && pCtrl->mpTarget != DAT_004e6e60
        && pCtrl->mpTarget->mpGroup != pCtrl->mpBody && !DAT_004e7ea1) {
        pCtrl->target_unlock(1);
        return 2;
    }
    if (Emc_env_away_req_flag_get(pCtrl)) {
        Emc_env_pos_get(pCtrl, my_pos);
        DAT_004e7ce0.density_away_pos_search(pCtrl->mAway_pos, my_pos);
        pCtrl->mAway_r = DAT_004e7ef0 / 2.0f;
        return 3;
    }
    if (pCtrl->mpTarget == DAT_004e6e60) {
        return 4;
    }
    return 0;
}

#endif
