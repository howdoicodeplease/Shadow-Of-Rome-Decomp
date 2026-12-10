// Recovered from emfa.cpp: emfa_move_wait at 0x4089e0, 896 bytes.
// group3 clean C

#ifndef RECOVERED_EMFA_MOVE_WAIT_CPP
#define RECOVERED_EMFA_MOVE_WAIT_CPP

extern unsigned int DAT_004ec270;
#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

struct EMFA_FREE {
    int m0;
    int m4;
    float mDist;
    short mc;
    short me;
    char pad10[0x17 - 0x10];
    unsigned char mFlag;
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int);
    virtual void v2(int, int);
};

class classCHARACTER {
public:
    char pad0[0x20];
    unsigned long mCondition;
    char pad1[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion_spline;
    char pad2[0x270 - 0x220];
    short mTimer;
    short mWait;
    int com_wep_ex_motion_calc(int);
    void com_wep_ex_motion_set(int, int);
};

class classEMNPC_EX : public classCHARACTER {
public:
    char pad3[0x73a - 0x278];
    unsigned char mRno;
    unsigned char mWep_type;
    char pad4[0x9a0 - 0x73c];
    unsigned char mEmnpc_free[96];
};

unsigned char emfa_wep_type_ck(classEMNPC_EX *pEm);

unsigned char emfa_move_wait(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = (EMFA_FREE *)pEm->mEmnpc_free;
    unsigned char flag;
    unsigned int mot_no;
    float range;
    pEm->mCondition |= 1;
    switch (pEm->mRno) {
    case 0:
        pFree->mFlag = 3;
        if (RAND() % 3 == 0) pFree->mFlag |= 4;
        pEm->mTimer = 30;
        pEm->mWait = 10;
        pFree->mFlag = 3;
        switch (emfa_wep_type_ck(pEm)) {
        case 0:
        case 1:
        case 2:
            pEm->mWep_type = 0;
            mot_no = 0;
            break;
        case 3:
            mot_no = 0;
            pEm->mWep_type = 1;
            break;
        case 4:
            pEm->mWep_type = 2;
            mot_no = 0;
            pFree->mFlag |= 4;
            break;
        default:
            pEm->mWep_type = 0;
            mot_no = 0;
            break;
        }
        if (RAND() % 3 == 0) pFree->mFlag |= 4;
        pEm->com_wep_ex_motion_set(pEm->com_wep_ex_motion_calc(0), 0);
        pEm->mpMotion_spline->v2(mot_no | 0xa00, 80);
        pEm->mRno++;
        break;
    case 1:
        if (pEm->mWait) pEm->mWait--;
        else flag = 1;
        if (pEm->mpMotion_spline->v1(0)) {
            switch (emfa_wep_type_ck(pEm)) {
            case 0:
            case 1:
            case 2:
                mot_no = 0;
                break;
            case 3:
                mot_no = 0;
                break;
            case 4:
                mot_no = 0;
                break;
            default:
                mot_no = 0;
                break;
            }
            pEm->com_wep_ex_motion_set(pEm->com_wep_ex_motion_calc(0), 0);
            pEm->mpMotion_spline->v2(mot_no | 0xa00, 64);
        }
        switch (pEm->mWep_type) {
        case 0:
            range = 350.0f;
            break;
        case 1:
            range = 500.0f;
            break;
        case 2:
            range = 450.0f;
            break;
        }
        if (!flag && pFree->mDist < range) return 1;
        break;
    }
    if (pEm->mTimer) {
        pEm->mTimer--;
    } else {
        return 1;
    }
    return 0;
}

#endif
