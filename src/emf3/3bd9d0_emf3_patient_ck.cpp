// Recovered from emf3.cpp: emf3_patient_ck at 0x3bd9d0, 288 bytes.
// group3 clean C

#ifndef RECOVERED_EMF3_PATIENT_CK_CPP
#define RECOVERED_EMF3_PATIENT_CK_CPP

class classCHARACTER {
public:
    unsigned char _pad_0[0x30];
    unsigned long mFlag;           // +0x30
    unsigned char _pad_38[0x90 - 0x38];
    float mPos[4];                 // +0x90
};
class classPLAYER : public classCHARACTER {};

struct EMF3_FREE {
    unsigned char _pad_0[0x10];
    short mPatient_timer;          // +0x10
    unsigned char _pad_12[2];
    unsigned char m14;             // +0x14
    unsigned char m15;             // +0x15
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[22];
    unsigned char mRno2; // +0x16
    unsigned char mRno3; // +0x17
    unsigned char _pad_18[0x514 - 0x18];
    classCHARACTER *mpTarget; // +0x514
    unsigned char _pad_518[4];
    void *mpWeapon; // +0x51c
    unsigned char _pad_520[0x739 - 0x520];
    unsigned char mEmnpc_rno1; // +0x739
    unsigned char _pad_73a[0x9a0 - 0x73a];
    EMF3_FREE mFree; // +0x9a0
};

extern classPLAYER *DAT_004e6e60;
extern "C" float sqrtf(float);

unsigned char emf3_patient_ck(classEMNPC_EX *pEm)
{
    EMF3_FREE *pFree;
    classPLAYER *pPl;

    pFree = &pEm->mFree;
    if (pEm->mRno2 == 33 || pEm->mRno2 == 48 || pEm->mRno2 == 50 || pEm->mRno2 == 32) {
        return 0;
    }
    if (pEm->mpTarget && (pEm->mpTarget->mFlag & 1)) {
        pPl = *(classPLAYER * volatile *)&DAT_004e6e60;
        if (sqrtf((pEm->mpTarget->mPos[0] - pPl->mPos[0]) * (pEm->mpTarget->mPos[0] - pPl->mPos[0]) +
                  (pEm->mpTarget->mPos[2] - pPl->mPos[2]) * (pEm->mpTarget->mPos[2] - pPl->mPos[2])) < 300.0f) {
            pFree->mPatient_timer = 0;
        }
    }
    if (pFree->mPatient_timer) {
        pFree->mPatient_timer--;
    } else {
        pFree->mPatient_timer = 600;
        if (pEm->mpWeapon) {
            pFree = &pEm->mFree;
            if (pEm->mFree.m14 != 1) {
                pFree->m15 = 33;
            } else {
                pFree->m15 = pEm->mRno2;
            }
            pFree->m14 = 1;
            pEm->mRno2 = 33;
            pEm->mRno3 = 0;
            pEm->mEmnpc_rno1 = 0;
            return 1;
        }
    }
    return 0;
}

#endif
