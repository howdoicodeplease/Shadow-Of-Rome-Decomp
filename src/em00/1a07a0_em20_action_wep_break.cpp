// Recovered from em00.cpp: em20_action_wep_break at 0x1a07a0, 556 bytes.

#ifndef RECOVERED_EM20_ACTION_WEP_BREAK_CPP
#define RECOVERED_EM20_ACTION_WEP_BREAK_CPP

// Draft for em20_action_wep_break at 0x1a07a0, 556 bytes.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classOBJ {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    char pad0[0x90 - 3];
    float mPos[4];                  // +0x90
    char pad1[0x382 - 0xa0];
    short m382;
};
class classEMNPC_EX {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    char pad0[0x20 - 3];
    unsigned long long m20;
    char pad1[0x90 - 0x28];
    float mPos[4];                  // +0x90
    char pad2[0x21c - 0xa0];
    classMOTION_SPLINE *mpMotion;
    char pad3[0x3a6 - 0x220];
    short m3a6;
    char pad4[0x750 - 0x3a8];
    short m750;
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    char pad1[0x6a4 - 0x632];
    classOBJ *mpTarget;
};
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void thread_mask(void *, int);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void motion_adj_neck_dir(classEMNPC_EX *, int);
extern "C" void target_unlock(classEM_CONTROLLER *, int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);

void em20_action_wep_break(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    switch (pCtrl->mTask_rno1) {
    case 0:
        if (pCtrl->mpTarget == 0) {
            func_23e230(pEm->mpMotion, 0, 0);
            func_253ba0(pEm, pCtrl);
            return;
        }
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(0xaff, 64);
        thread_mask(pCtrl, 0);
        motion_adj_neck_dir(pEm, -1);
        pEm->m750 = 1;
        pEm->m3a6 &= ~0x100;
        pCtrl->mTask_rno1++;
    case 1:
        if (seq_get(pEm->mpMotion, 0) & 0x40000000) {
            if (pCtrl->mpTarget) {
                if (pCtrl->mpTarget->m2 == 37 || pCtrl->mpTarget->m2 == 38 || pCtrl->mpTarget->m2 == 39) {
                    se_call(0x17390600, (unsigned int)pCtrl->mpTarget, pCtrl->mpTarget->mPos, 0, 0, 0);
                }
                pCtrl->mpTarget->m382 = -1;
                target_unlock(pCtrl, 2);
                pEm->m3a6 |= 0x100;
            }
            pCtrl->mTask_rno1++;
        }
    case 2:
        if (pEm->mpMotion->v1(0)) {
            func_23e230(pEm->mpMotion, 0, 0);
            pCtrl->mTask_rno1++;
            func_253ba0(pEm, pCtrl);
        }
        if (frame_no_get(pEm->mpMotion, 0) == 87 && (pEm->m3a6 & 0x100)) {
            se_call_setid_com(0x2200090a, (unsigned int)pEm, pEm->m1, pEm->m2, pEm->mPos, 0, 0, 0);
        }
        break;
    }
    pEm->m20 |= 1;
}

#endif
