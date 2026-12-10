// Recovered from em22.cpp: em22_turn at 0x35cea0, 508 bytes.
// em22 turn: pick turn motion by angle and distance

#ifndef RECOVERED_EM22_TURN_CPP
#define RECOVERED_EM22_TURN_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int motion, unsigned int attr);
    void frame_add_set(int, unsigned int);
};

class classOBJ_MODEL;

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x02
    void throw_param_set(int, classOBJ_MODEL *);
};

struct EM22_FREE {
    unsigned char _pad_0[0xc];
    float mDist;                    // +0x0c
    short mDir;                     // +0x10
    unsigned char _pad_12[0x19 - 0x12];
    unsigned char m19;              // +0x19
    unsigned char _pad_1a[0x23 - 0x1a];
    unsigned char m23;              // +0x23
    unsigned char _pad_24[0x2c - 0x24];
    unsigned char m2c;              // +0x2c
    unsigned char _pad_2d[0x35 - 0x2d];
    unsigned char m35;              // +0x35
    unsigned char m36;              // +0x36
    unsigned char m37;              // +0x37
    unsigned char m38;              // +0x38
    unsigned char m39;              // +0x39
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0xb2 - 0x28];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    int mTimer;                     // +0x270
    unsigned char _pad_274[0x4c9 - 0x274];
    signed char mGuard_flag;        // +0x4c9
    unsigned char _pad_4ca[3];
    signed char mMuteki_flag;       // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    classCHARACTER *mpTarget;       // +0x514
    unsigned char _pad_518[4];
    classWEAPON *mpWeapon[2];       // +0x51c
    unsigned char _pad_524[0x651 - 0x524];
    unsigned char m651;             // +0x651
    unsigned char _pad_652[0x739 - 0x652];
    unsigned char mEmnpc_rno1;      // +0x739
    unsigned char _pad_73a[0x9a0 - 0x73a];
    EM22_FREE mFree;                // +0x9a0
    void com_attack_param_init(int, int);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    void em_com_attack_horming(classOBJ_MODEL *, int);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

extern "C" int Dir_ck(short, short, short);

unsigned char em22_turn(classEMNPC_EX *pEm)
{
    EM22_FREE *pFree;
    int dir;

    pFree = &pEm->mFree;
    switch (pEm->mRno3) {
    case 0:
        pFree->m37 = 0;
        dir = (short)Dir_ck(pEm->mDir_y, pFree->mDir, 1024);
        pFree->m23 = 0;
        if (!dir) {
            pFree->m19 = 1;
            dir = (short)Dir_ck(pEm->mDir_y, pFree->mDir, 200);
            if (pFree->mDist < 300.0f) {
                if (dir > 0) {
                    pEm->mpMotion->set(0x50a07, 64);
                } else {
                    pEm->mpMotion->set(0x50a08, 64);
                }
                pEm->mpMotion->frame_add_set(288, 0);
            } else {
                pEm->mpMotion->set(0xa01, 64);
            }
            pEm->mRno3 = 20;
        } else {
            pFree->m19 = 1;
            pEm->mpMotion->set(0x50a06, 64);
            pEm->mpMotion->frame_add_set(288, 0);
            pEm->mRno3 = 30;
        }
        break;
    case 20:
        pFree->m19 = 1;
        if (pEm->mpMotion->end_check(0))
            return 1;
        pEm->em_com_attack_horming((classOBJ_MODEL *)pEm->mpTarget, 60);
    case 30:
        if (pEm->mpMotion->end_check(0))
            return 1;
        pEm->em_com_attack_horming((classOBJ_MODEL *)pEm->mpTarget, 90);
        break;
    }
    return 0;
}

#endif
