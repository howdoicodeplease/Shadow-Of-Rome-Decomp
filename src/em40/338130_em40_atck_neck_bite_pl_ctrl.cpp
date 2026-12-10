// Recovered from em40.cpp: em40_atck_neck_bite_pl_ctrl at 0x338130, 828 bytes.
// small clean C

#ifndef RECOVERED_EM40_ATCK_NECK_BITE_PL_CTRL_CPP
#define RECOVERED_EM40_ATCK_NECK_BITE_PL_CTRL_CPP

class classCAMERA_CTRL {
public:
    int set_1on1_aux_camera(float *pos0, float *pos1, float rate0, float rate1, short ang0, short ang1, unsigned char type);
};

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
    unsigned int seq_get(unsigned int track_no);
    unsigned int frame_no_get(unsigned int track_no);
    void null_dir_y_hosei(short dir);
    void move_sub_rotate_y(short dir, unsigned int track_no);
};

class classOBJ {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                  // +0x90
};

class classPLAYER {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x21c - 0xa0];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x484 - 0x220];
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
    unsigned char _pad_38[0x21c - 0x38];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x9a0 - 0x220];
    EM40_FREE mFree;                // +0x9a0
};

class classOBJ_MODEL;

class classCHARACTER {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;            // +0x16
    unsigned char _pad_17[0x90 - 0x17];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x12];
    short mAng_y;                   // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    float (*mpBase)[4][4];          // +0xe0
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x244 - 0x220];
    float mSpd_xz;                  // +0x244
    float mSpd_y;                   // +0x248
    unsigned char _pad_24c[0x4c8 - 0x24c];
    signed char mJump_flag;         // +0x4c8
    unsigned char _pad_4c9[0x584 - 0x4c9];
    classEMNPC_EX *mpAttacker;      // +0x584
    unsigned char _pad_588[0x665 - 0x588];
    signed char mDamage_mode;       // +0x665
    short mDamage_timer;            // +0x666
    signed char mDamage_type;       // +0x668
    void com_damage_init(int id, int a, int b, int c, signed char d);
    int com_damage_move(void);
    void aux_control_end(int flag);
};

extern classPLAYER *DAT_004e6e60;
extern classCAMERA_CTRL DAT_00523230;
extern unsigned int DAT_005233a4;
extern float DAT_004b1598 __attribute__((section(".sdata")));
extern float DAT_004b159c __attribute__((section(".sdata")));
extern short DAT_004b15a0 __attribute__((section(".sdata")));

extern int Pl_life_set(classCHARACTER *, int, int);
extern void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern void Call_dmg_se(classCHARACTER *, unsigned int, unsigned char);
extern void Pos_set(classCHARACTER *, float, float, float);

int em40_atck_neck_bite_pl_ctrl(classCHARACTER *pCh)
{
    EM40_FREE *pFree;

    pFree = &pCh->mpAttacker->mFree;
    switch (pCh->mRno2) {
    case 0:
        pCh->com_damage_init(68, 0, 400, 0, 0);
        pCh->mRno2++;
        DAT_005233a4 = 0;
    case 1:
        if (pCh->mDamage_type == 4 || pCh->mDamage_type == 30) {
            classPLAYER *pPl = DAT_004e6e60;

            DAT_00523230.set_1on1_aux_camera(pPl->mPos, pPl->mpTarget->mPos, DAT_004b1598, DAT_004b159c, 64, DAT_004b15a0, 6);
        }
        if (pCh->mpAttacker->mpMotion_spline->seq_get(0) & 0x80000000) {
            Pl_life_set(pCh, -120, 0);
            se_call(0xf400900, (unsigned int)pCh, pCh->mPos, 0, 0, 0);
        }
        switch (pCh->mpMotion_spline->frame_no_get(0)) {
        case 8:
            Call_dmg_se(pCh, 0x500050c, 0);
            break;
        }
        switch (pCh->mDamage_mode) {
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
    case 2: {
        classPLAYER *pPl = DAT_004e6e60;

        if (pPl->mpMotion_spline->frame_no_get(0) < 50) {
            DAT_00523230.set_1on1_aux_camera(pPl->mPos, pPl->mpTarget->mPos, DAT_004b1598, DAT_004b159c, 0, DAT_004b15a0, 14);
        }
        if (pCh->com_damage_move()) {
            pCh->mDamage_mode = 0;
            pCh->mDamage_timer = 60;
            pCh->aux_control_end(1);
            pCh->mDamage_type = 2;
            Pos_set(pCh, 0.0f, 0.4f * (pCh->mpBase[0][3][1] - pCh->mPos[1]), 0.0f);
            pCh->mJump_flag = 1;
            pCh->mSpd_y = -8.0f;
            pCh->mSpd_xz = 0.0f;
            pCh->mpMotion_spline->null_dir_y_hosei(pCh->mAng_y - 1024);
            pCh->mpMotion_spline->move_sub_rotate_y(-1024, 0);
            pCh->mPos[1] -= 60.0f;
            pCh->mpMotion_spline->set(0x150a7e, 64);
        }
        break;
    }
    }
    return 0;
}

#endif
