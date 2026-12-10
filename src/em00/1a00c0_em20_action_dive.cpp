// Recovered from em00.cpp: em20_action_dive at 0x1a00c0, 788 bytes.
// group3 clean C

#ifndef RECOVERED_EM20_ACTION_DIVE_CPP
#define RECOVERED_EM20_ACTION_DIVE_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, unsigned int attr);
    unsigned char _pad_4[0x30];
    unsigned int m34;               // +0x34
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;       // +0x631
    unsigned char mTask_rno2;       // +0x632
};

struct EM20_FREE {
    unsigned char _pad_0[0x33];
    signed char m33;                // +0x33
};

class classEMNPC_EX {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char _pad_3[0x1d];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x17c];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x24];
    float m244;                     // +0x244
    float m248;                     // +0x248
    unsigned char _pad_24c[0x15a];
    short m3a6;            // +0x3a6
    unsigned char _pad_3a8[0x120];
    signed char m4c8;               // +0x4c8
    unsigned char _pad_4c9[0x267];
    signed char m730;               // +0x730
    unsigned char _pad_731[0x1f];
    unsigned short m750;            // +0x750
    unsigned char _pad_752[0x24e];
    EM20_FREE mFree;                // +0x9a0
};

extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
extern "C" void motion_adj_neck_dir(classEMNPC_EX *, int);
extern "C" void Pos_set(classEMNPC_EX *, float, float, float);
extern "C" int Effect_get_water_height(float *, float *);
extern "C" void Set_tbl_efc_pos(unsigned short, unsigned short, unsigned int, float *);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);

void em20_action_dive(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    EM20_FREE *pFree = &pEm->mFree;

    switch (pCtrl->mTask_rno1) {
    case 0:
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->set(2687, 64);
        thread_mask(pCtrl, 0);
        motion_adj_neck_dir(pEm, -1);
        pEm->m750 = 1;
        pEm->m248 = 20.0f;
        pEm->m244 = 20.0f;
        pCtrl->mTask_rno1++;
        pEm->m3a6 |= 0x8000;
        break;
    case 1:
        Pos_set(pEm, 0.0f, 0.0f, pEm->m248);
        if (frame_no_get(pEm->mpMotion, 0) > 4) {
            pCtrl->mTask_rno1++;
            pCtrl->mTask_rno2 = 0;
            pEm->m4c8 = 1;
            se_call_setid_com(0x1200090a, (unsigned int)pEm, pEm->m1, pEm->m2, pEm->mPos, 0, 0, 0);
        }
        break;
    case 2: {
        float v[4];

        pEm->m730 |= 6;
        switch (pCtrl->mTask_rno2) {
        case 0:
            if (frame_no_get(pEm->mpMotion, 0) >= 18) {
                frame_add_set(pEm->mpMotion, 0, 0);
                pCtrl->mTask_rno2++;
            }
            break;
        case 1:
            if (pEm->m244 < -10.0f) {
                frame_add_set(pEm->mpMotion, 256, 0);
                pCtrl->mTask_rno2++;
            }
            break;
        case 2:
            if (pEm->mpMotion->end_check(0)) {
                frame_add_set(pEm->mpMotion, 0, 0);
                pCtrl->mTask_rno2++;
            }
            break;
        }
        if (pEm->m4c8) {
            Pos_set(pEm, 0.0f, pEm->m244, pEm->m248);
            pEm->m244 -= 1.0f;
            pEm->mpMotion->m34 |= 8;
        }
        if (pFree->m33 == 0 && Effect_get_water_height(pEm->mPos, &v[1]) == 1 && pEm->mPos[1] <= v[1]) {
            v[0] = pEm->mPos[0];
            v[2] = pEm->mPos[2];
            v[3] = 1.0f;
            Set_tbl_efc_pos(6, 2, 0x8000, v);
            Set_tbl_efc_pos(6, 3, 0x8000, v);
            pFree->m33 = 1;
            se_call(0x14060800, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
        }
        break;
    }
    }
    pEm->mCondition |= 1;
}

#endif
