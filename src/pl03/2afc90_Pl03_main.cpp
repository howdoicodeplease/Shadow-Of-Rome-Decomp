// Recovered from pl03.cpp: Pl03_main at 0x2afc90, 612 bytes.

#ifndef RECOVERED_PL03_MAIN_CPP
#define RECOVERED_PL03_MAIN_CPP

class classOBJ_MODEL;
class classPLAYER;

class classMOTION_SPLINE {
public:
    unsigned char _pad_0[0x34];
    unsigned int m34;               // +0x34
};

struct PL03_STAT {
    unsigned char _pad_0[0x42];
    unsigned char m42;              // +0x42
    unsigned char m43;              // +0x43
};

class classPL03_CTRL {
public:
    unsigned char _pad_0[0x3a4];
    PL03_STAT *m3a4;                // +0x3a4
};

struct PL03_LINK {
    classPL03_CTRL *m0;             // +0x00
    unsigned char _pad_4[0x14];
    classOBJ_MODEL *m18;            // +0x18
};

class classPL03_OWNER {
public:
    unsigned char _pad_0[0x3a4];
    PL03_LINK *m3a4;                // +0x3a4
};

class classPLAYER {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x38c - 0x220];
    classPL03_OWNER *m38c;          // +0x38c
    unsigned char _pad_390[0x514 - 0x390];
    classOBJ_MODEL *mpTarget;       // +0x514
    unsigned char _pad_518[0x6c4 - 0x518];
    unsigned char mAttack_rno0;     // +0x6c4
    unsigned char _pad_6c5[0x6cc - 0x6c5];
    unsigned int mAttack_ctrl_flag; // +0x6cc
};

extern unsigned int DAT_00552548;
extern void (*DAT_00465310[])(classPLAYER *);
extern void (*DAT_00465430[])(classPLAYER *);
extern void (*DAT_00465550[])(classPLAYER *);

extern "C" int com_wep_ex_motion_calc__14classCHARACTERFi(classPLAYER *, int);
extern "C" void com_wep_ex_motion_set__14classCHARACTERFii(classPLAYER *, int, int);

#define RNO_SET(p, v) (*(unsigned int *)&(p)->mRno0 = (v) + (p)->mRno0)

void Pl03_main(classPLAYER *pPl)
{
    PL03_STAT *pStat;

    if (pPl->m38c == 0) return;
    if (DAT_00552548 & 1) pPl->mCondition |= 0x20000000000000UL;
    pStat = pPl->m38c->m3a4->m0->m3a4;
    pPl->mpTarget = pPl->m38c->m3a4->m18;
    com_wep_ex_motion_set__14classCHARACTERFii(pPl, com_wep_ex_motion_calc__14classCHARACTERFi(pPl, 0), 0);
    if (!(DAT_00552548 & 0x20)) {
        switch (pStat->m42) {
        case 0:
            if (pPl->mRno1 != 3) {
                RNO_SET(pPl, (pStat->m43 << 24) + 0x300);
                pPl->mAttack_ctrl_flag = 0;
            }
            break;
        case 3:
            if (pPl->mRno1 != 4) {
                RNO_SET(pPl, (pStat->m43 << 24) + 0x400);
                pPl->mAttack_ctrl_flag = 0;
            }
            break;
        case 4:
            if (pPl->mRno1 != 5 && pPl->mRno1 != 68) {
                RNO_SET(pPl, (pStat->m43 << 24) + 0x500);
                pPl->mAttack_ctrl_flag = 0;
            }
            break;
        case 5:
            if (pPl->mRno1 != 54 && pPl->mRno1 != 68) {
                RNO_SET(pPl, 0x3600);
                pPl->mAttack_ctrl_flag = 0;
            }
            break;
        case 6:
            if (pPl->mRno1 != 2) {
                RNO_SET(pPl, 0x200);
                pPl->mAttack_ctrl_flag = 0;
            }
            break;
        }
    }
    if (pPl->mRno2) DAT_00465310[pPl->mRno1](pPl);
    DAT_00465430[pPl->mRno1](pPl);
    if (pPl->mAttack_ctrl_flag & 3) {
        pPl->mCondition |= 0x40000000;
        DAT_00465550[pPl->mAttack_rno0](pPl);
    }
    pPl->mpMotion_spline->m34 |= 8;
}

#endif
