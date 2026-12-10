// Recovered from em2e.cpp: Em2e_init at 0x379760, 428 bytes.
// small clean C

#ifndef RECOVERED_EM2E_INIT_CPP
#define RECOVERED_EM2E_INIT_CPP

class classCHARACTER;
class classWEAPON;

struct MOTION_SPLINE_WORK {
    unsigned char _pad_0[0x34];
    unsigned int mAttr;
};

struct EM2E_FREE {
    int m00;                // +0x00
    int m04;                // +0x04
    float mDist;            // +0x08
    unsigned char _pad_0c[0x1a - 0x0c];
    short m1a;              // +0x1a
    unsigned char _pad_1c[2];
    short m1e;              // +0x1e
    short m20;              // +0x20
    unsigned char _pad_22[2];
    unsigned char m24;      // +0x24
    unsigned char _pad_25[2];
    unsigned char m27;      // +0x27
    unsigned char _pad_28[4];
    signed char m2c;        // +0x2c
    signed char m2d;        // +0x2d
    unsigned char m2e;      // +0x2e
    unsigned char _pad_2f;
    unsigned char m30;      // +0x30
    unsigned char m31;      // +0x31
    unsigned char m32;      // +0x32
    unsigned char _pad_33[2];
    unsigned char m35;      // +0x35
    unsigned char m36;      // +0x36
    unsigned char m37;      // +0x37
    unsigned char m38;      // +0x38
    unsigned char m39;      // +0x39
    unsigned char m3a;      // +0x3a
    unsigned char _pad_3b;
    short m3c;              // +0x3c
    short m3e;              // +0x3e
    unsigned char _pad_40[3];
    unsigned char m43;      // +0x43
    unsigned char _pad_44;
    unsigned char m45;      // +0x45
    unsigned char _pad_46[2];
    int m48;                // +0x48
    unsigned char m4c;      // +0x4c
    signed char m4d;        // +0x4d
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[21];
    unsigned char mRno1; // +0x15
    unsigned char mRno2; // +0x16
    unsigned char mRno3; // +0x17
    unsigned char mFree0; // +0x18
    unsigned char mFree1; // +0x19
    unsigned char mFree2; // +0x1a
    unsigned char _pad_1b[0x21c - 0x1b];
    MOTION_SPLINE_WORK *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x448 - 0x220];
    unsigned long mAttribute; // +0x448
    unsigned char _pad_450[0x698 - 0x450];
    void *mpMove_func_adr; // +0x698
    void *mpDamage_func_adr; // +0x69c
    void *mpDie_func_adr; // +0x6a0
    unsigned char _pad_6a4[8];
    void *mpFall_func_adr; // +0x6ac
    unsigned char _pad_6b0[24];
    void *mpDamage_set_func_adr; // +0x6c8
    unsigned char _pad_6cc[4];
    void *mpModel_ctrl_func_adr; // +0x6d0
    unsigned char _pad_6d4[60];
    unsigned int mCtrl_attr; // +0x710
    unsigned int mCtrl_attr2; // +0x714
    unsigned char _pad_718[8];
    unsigned int mDamage_mask_flag; // +0x720
    unsigned char _pad_724[0x9a0 - 0x724];
    signed char mEmnpc_free[96]; // +0x9a0
};

extern "C" void em2e_move(void);
extern "C" void em2e_damage(void);
extern "C" void em2e_damage_set(void);
extern "C" void em2e_die(void);
extern "C" void em2e_fall(void);
extern "C" void em2e_model_ctrl(void);
extern "C" classWEAPON *weapon_equip(classEMNPC_CORE *, int, int, int, int, float *, int);
extern "C" void Hp_bar_init(unsigned char);

void Em2e_init(classEMNPC_CORE *pEm)
{
    EM2E_FREE *pFree = (EM2E_FREE *)pEm->mEmnpc_free;

    pEm->mpMove_func_adr = (void *)em2e_move;
    pEm->mpDamage_func_adr = (void *)em2e_damage;
    pEm->mpDamage_set_func_adr = (void *)em2e_damage_set;
    pEm->mpDie_func_adr = (void *)em2e_die;
    pEm->mpFall_func_adr = (void *)em2e_fall;
    pEm->mCtrl_attr |= 0x12200;
    pEm->mCtrl_attr2 |= 1;
    pEm->mAttribute |= 0x64000000000;
    pEm->mpModel_ctrl_func_adr = (void *)em2e_model_ctrl;
    pEm->mRno1 = 1;
    pEm->mRno2 = 0;
    pEm->mRno3 = 0;
    pEm->mDamage_mask_flag |= 0x20000;
    pEm->mFree0 = 0;
    pEm->mFree1 = 0;
    pEm->mFree2 = 0;
    pFree->m27 = 0;
    pFree->m04 = 0;
    pFree->mDist = 0;
    pFree->m00 = 0;
    pFree->m24 = 0;
    pFree->m4c = 0;
    pFree->m2e = 1;
    pFree->m4d = -1;
    pFree->m2d = -1;
    pFree->m2c = -1;
    pFree->m1e = 600;
    pFree->m20 = 800;
    pFree->m1a = 300;
    pFree->m30 = 0;
    pFree->m35 = 0;
    pFree->m31 = 0;
    pFree->m32 = 1;
    pFree->m38 = 10;
    pFree->m37 = 0;
    pFree->m36 = 0;
    pFree->m39 = 0;
    pFree->m3a = 0;
    pFree->m3c = 0;
    pFree->m3e = 0;
    pFree->mDist = 10000.0f;
    pFree->m43 = 0;
    pFree->m45 = 0;
    pFree->m48 = 0;
    pEm->mpMotion_spline->mAttr |= 0x90;
    weapon_equip(pEm, 105, 0, 0, 8, 0, -1);
    weapon_equip(pEm, 106, 0, 0, 9, 0, -1);
    Hp_bar_init(1);
}

#endif
