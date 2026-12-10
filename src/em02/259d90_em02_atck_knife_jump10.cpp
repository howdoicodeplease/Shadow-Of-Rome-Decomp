// Recovered from em02.cpp: em02_atck_knife_jump10 at 0x259d90, 272 bytes.
// virtual motion calls; horming runs whatever the motion check returns

#ifndef RECOVERED_EM02_ATCK_KNIFE_JUMP10_CPP
#define RECOVERED_EM02_ATCK_KNIFE_JUMP10_CPP

extern "C" float sqrtf(float);

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    float mPos[4]; // +0x90
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};

class classEMNPC_CORE {
public:
    void em_com_attack_horming(classOBJ_MODEL * pObj, int rot);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x90];
    float mPos[4]; // +0x90
    unsigned char _pad_a0[380];
    classMOTION_SPLINE * mpMotion; // +0x21c
    unsigned char _pad_220[36];
    float mSpd_y; // +0x244
    float mSpd_z; // +0x248
    unsigned char _pad_24c[636];
    signed char mJump_flag; // +0x4c8
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[1585];
    unsigned char mTask_rno1; // +0x631
    unsigned char _pad_632[106];
    classOBJ_MODEL * mpCharacter_target; // +0x69c
};

void em02_atck_knife_jump10(classEMNPC_EX * pEm, classEM_CONTROLLER * pCtrl)
{
    classOBJ_MODEL * pObj;
    float dist;

    pObj = pCtrl->mpCharacter_target;
    if (pEm->mpMotion->v1(0)) {
    pEm->mSpd_z = 0.0f;
    if (pObj) {
        dist = sqrtf((pObj->mPos[0] - pEm->mPos[0]) * (pObj->mPos[0] - pEm->mPos[0]) + (pObj->mPos[2] - pEm->mPos[2]) * (pObj->mPos[2] - pEm->mPos[2]));
        if (dist > 500.0f) dist = 500.0f;
        pEm->mSpd_z = dist / 36.0f;
    }
    pEm->mSpd_y = 16.833334f;
    pEm->mJump_flag = 1;
    pEm->mpMotion->frame_add_set(1339, 64);
    pCtrl->mTask_rno1++;
    }
    if (pObj) ((classEMNPC_CORE *)pEm)->em_com_attack_horming(pObj, 64);
}

#endif
