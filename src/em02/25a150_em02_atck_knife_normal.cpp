// Recovered from em02.cpp: em02_atck_knife_normal at 0x25a150, 932 bytes.
// Knife normal: m520-zero guard runs func_250fd0(10,15,64)/func_253ba0 and returns; state 0 ORs 0x80000000, thread_mask, func_1b9b10(2,11), com_wep_motion_set, frame 2611/64, masks m71d and copies work+0x3c into the m270 short with a zero fallback to 1; state 1 on motion end plays frame 308 and advances; state 2 on motion end splits on work+0x39 (zero: frame 309/state 20; else frame 310/OR 0x80000000/func_1b9b10(2,12)/mask/state 10); state 10 decrements m270 and either replays frame 1332/state 2, plays frame 312 with func_1b9b10(2,13) for work39>1, or frame 311/state 20; state 20 on motion end runs func_23e230/func_253ba0; tail runs func_1b9920 and horming.

#ifndef RECOVERED_EM02_ATCK_KNIFE_NORMAL_CPP
#define RECOVERED_EM02_ATCK_KNIFE_NORMAL_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classWORK {
public:
    char pad0[0x39];
    unsigned char m39;
    char pad1[0x3c - 0x3a];
    int m3c;
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    char pad1[0x69c - 0x632];
    unsigned int m69c;
    char pad2[0xb54 - 0x6a0];
    classWORK *mB54;
};
class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long long m20;
    char pad1[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x270 - 0x220];
    union {
        int m270;
        short m270s;
    } u;
    char pad3[0x520 - 0x274];
    unsigned int m520;
    char pad4[0x71d - 0x524];
    unsigned char m71d;
};
extern "C" void func_250fd0(classEMNPC_EX *, int, int, int);
extern "C" void func_253ba0(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void thread_mask(void *, int);
extern "C" void func_1b9b10(classEMNPC_EX *, int, int);
extern "C" void com_wep_motion_set(classEMNPC_EX *);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_1b9920(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, void *, int);

void em02_atck_knife_normal(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    void *horming = (void *)pCtrl->m69c;
    int work39 = pCtrl->mB54->m39;
    if (pEm->m520 == 0) {
        func_250fd0(pEm, 10, 15, 64);
        func_253ba0(pEm, pCtrl);
        return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->m20 |= 0x80000000ULL;
        thread_mask(pCtrl, 0);
        func_1b9b10(pEm, 2, 11);
        com_wep_motion_set(pEm);
        pEm->mpMotion->frame_add_set(2611, 64);
        pEm->m71d &= 0xcf;
        pEm->u.m270s = pCtrl->mB54->m3c;
        if (pEm->u.m270s == 0)
            pEm->u.m270 = 1;
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            pEm->mpMotion->frame_add_set(308, 64);
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        if (pEm->mpMotion->v1(0) != 0) {
            if (work39 != 0) {
                pEm->mpMotion->frame_add_set(310, 64);
                pEm->m20 |= 0x80000000ULL;
                func_1b9b10(pEm, 2, 12);
                pEm->m71d &= 0xcf;
                pCtrl->mTask_rno1 = 10;
            } else {
                pEm->mpMotion->frame_add_set(309, 64);
                pCtrl->mTask_rno1 = 20;
            }
        }
        break;
    case 10:
        if (pEm->mpMotion->v1(0) != 0) {
            if (work39 == 0)
                goto frame311;
            if (--pEm->u.m270s != 0) {
                pEm->m20 |= 0x80000000ULL;
                func_1b9b10(pEm, 2, 11);
                com_wep_motion_set(pEm);
                pEm->mpMotion->frame_add_set(1332, 64);
                pEm->m71d &= 0xcf;
                pCtrl->mTask_rno1 = 2;
            } else if (work39 > 1) {
                pEm->mpMotion->frame_add_set(312, 64);
                pEm->m20 |= 0x80000000ULL;
                func_1b9b10(pEm, 2, 13);
                pEm->m71d &= 0xcf;
                pCtrl->mTask_rno1 = 20;
            } else {
frame311:
                pEm->mpMotion->frame_add_set(311, 64);
                pCtrl->mTask_rno1 = 20;
            }
        }
        break;
    case 20:
        if (pEm->mpMotion->v1(0) != 0) {
            func_23e230(pEm->mpMotion, 0, 0);
            func_253ba0(pEm, pCtrl);
        }
        break;
    }
    func_1b9920(pEm);
    if (horming != 0)
        em_com_attack_horming(pEm, horming, 64);
}

#endif
