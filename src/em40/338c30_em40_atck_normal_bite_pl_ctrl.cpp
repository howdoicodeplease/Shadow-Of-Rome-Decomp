// Recovered from em40.cpp: em40_atck_normal_bite_pl_ctrl at 0x338c30, 688 bytes.
// small clean C

#ifndef RECOVERED_EM40_ATCK_NORMAL_BITE_PL_CTRL_CPP
#define RECOVERED_EM40_ATCK_NORMAL_BITE_PL_CTRL_CPP

class classCAMERA_CTRL;

class classMOTION_SPLINE {
public:
    void frame_add_set(int add, unsigned int work_attr);
};

class classOBJ {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                  // +0x90
};

class classPLAYER {
public:
    unsigned char _pad_0[0x38];
    unsigned long mDamage_flag;     // +0x38
    unsigned char _pad_40[0x90 - 0x40];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x484 - 0xa0];
    classOBJ *mpTarget;             // +0x484
};

struct EM40_FREE {
    unsigned char _pad_0[2];
    signed char mBite_step;         // +0x2
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x9a0 - 0x38];
    EM40_FREE mFree;                // +0x9a0
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;            // +0x16
    unsigned char _pad_17[0x21c - 0x17];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x382 - 0x220];
    short mLife;                    // +0x382
    unsigned char _pad_384[0x584 - 0x384];
    classEMNPC_EX *mpAttacker;      // +0x584
    unsigned char _pad_588[0x665 - 0x588];
    signed char mDamage_mode;       // +0x665
    void com_damage_init(int id, int a, int b, int c, signed char d);
    int com_damage_move(void);
    void aux_control_end(int flag);
};

extern classPLAYER *DAT_004e6e60;
extern char DAT_00523230[];
extern unsigned int DAT_005233a4;

extern int set_1on1_aux_camera(classCAMERA_CTRL *, float *, float *, float, float, short, short, unsigned char);

int em40_atck_normal_bite_pl_ctrl(classCHARACTER *pCh)
{
    EM40_FREE *pFree;
    classPLAYER *pPl;

    pFree = &pCh->mpAttacker->mFree;
    pPl = DAT_004e6e60;
    switch (pCh->mRno2) {
    case 0:
        pCh->com_damage_init(67, 0, 0, 0, 0);
        pCh->mRno2++;
        DAT_005233a4 = 0;
    case 1:
        if (pCh->mDamage_mode) {
            set_1on1_aux_camera((classCAMERA_CTRL *)DAT_00523230, pPl->mPos, pPl->mpTarget->mPos, 0.6f, 0.75f, 0, 0, 14);
        } else {
            set_1on1_aux_camera((classCAMERA_CTRL *)DAT_00523230, pPl->mPos, pPl->mpTarget->mPos, 0.6f, 0.75f, 0, 0, 15);
        }
        switch (pCh->mDamage_mode) {
        case 0:
            if (pFree->mBite_step == 1) {
                pCh->mDamage_mode = 1;
            }
            break;
        case 16:
        case 17:
            pFree->mBite_step = pCh->mDamage_mode;
            pCh->mDamage_mode += 8;
            break;
        case 25:
            if (pFree->mBite_step == 32) {
                pCh->mDamage_mode = 32;
                pCh->mRno2 = 2;
            }
            break;
        }
        if (pCh->mpAttacker->mCondition2 & 0x4fe) {
            pCh->aux_control_end(0);
            return 1;
        }
        if (pCh->com_damage_move()) {
            pCh->aux_control_end(0);
            return 1;
        }
        break;
    case 2:
        set_1on1_aux_camera((classCAMERA_CTRL *)DAT_00523230, pPl->mPos, pPl->mpTarget->mPos, 0.6f, 0.75f, 0, 0, 15);
        if (pPl->mDamage_flag & 8) {
            pCh->mRno2++;
        }
    case 3:
        if (pCh->com_damage_move()) {
            if (pCh->mLife >= 0) {
                pCh->aux_control_end(0);
            } else {
                pCh->mpMotion_spline->frame_add_set(0, 0);
                pCh->aux_control_end(1);
            }
            return 1;
        }
        break;
    }
    return 0;
}

#endif
