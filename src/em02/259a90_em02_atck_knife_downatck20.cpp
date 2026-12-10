// Recovered from em02.cpp: em02_atck_knife_downatck20 at 0x259a90, 204 bytes.
// sibling of knife_jump20

// Recovered from em02.cpp: em02_atck_knife_downatck20 at 0x259a90, 204 bytes.
// Fall: drop the y speed by 1.5 and offset by it; restart the motion when it
// ends; on landing (+0x4c8 clear) set attack param (2, 15), play frame 1344 and advance, else keep the
// motion's loop bit.

#ifndef RECOVERED_EM02_ATCK_KNIFE_DOWNATCK20_CPP
#define RECOVERED_EM02_ATCK_KNIFE_DOWNATCK20_CPP

class classOBJ_MODEL;

class classCHARACTER {
public:
    void com_attack_param_init(int, int);
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
    void frame_set(int, unsigned int);
    char pad4[0x34 - 4];
    unsigned int m34;
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x21c];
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
};

void Pos_set(classOBJ_MODEL *, float, float, float);

void em02_atck_knife_downatck20(classEMNPC_EX * pEm, classEM_CONTROLLER * pCtrl)
{
    pEm->mSpd_y -= 1.5f;
    Pos_set((classOBJ_MODEL *)pEm, 0.0f, pEm->mSpd_y, pEm->mSpd_z);
    if (pEm->mpMotion->v1(0)) {
        pEm->mpMotion->frame_set(0, 0);
    }
    if (pEm->mJump_flag == 0) {
        ((classCHARACTER *)pEm)->com_attack_param_init(2, 15);
        pEm->mpMotion->frame_add_set(1344, 64);
        pCtrl->mTask_rno1++;
    } else {
        pEm->mpMotion->m34 |= 8;
    }
}

#endif
