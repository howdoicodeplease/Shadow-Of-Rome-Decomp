// Recovered from emf3.cpp: emf3_move00 at 0x3bd290, 364 bytes.
// small thread clean C

#ifndef RECOVERED_EMF3_MOVE00_CPP
#define RECOVERED_EMF3_MOVE00_CPP

// emf3_move00  0x3bd290  (364 bytes)  from emf3.cpp
// Enemy f3 move state 00: on entry picks the motion table entry for the
// current sub state (state 0 also sets the extra weapon motion), sets the
// motion and its condition bits; then waits for the motion to end and
// leaves the state.  Every frame it homes the attack on the target.

struct EMF3_MOT_TBL {
    unsigned short mNo;             // +0x0
    unsigned short mNo_hi;          // +0x2
    unsigned int mBlend;            // +0x4
    unsigned long mCondition;       // +0x8
};

class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void motion_set(int no, unsigned int blend);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;            // +0x16
    unsigned char mAct_rno;         // +0x17
    unsigned char _pad_18[8];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x514 - 0x220];
    classOBJ_MODEL *mpTarget;       // +0x514
    unsigned char _pad_518[0x739 - 0x518];
    unsigned char mEmnpc_rno1;      // +0x739
    void com_wep_ex_motion_set(int type, int no);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    void em_com_attack_horming(classOBJ_MODEL *pTarget, int spd);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

extern EMF3_MOT_TBL DAT_00484b90[];

void emf3_move00(classEMNPC_EX *pEm)
{
    unsigned char tbl_no;
    EMF3_MOT_TBL *mot_tbl;

    tbl_no = 0;
    switch (pEm->mAct_rno) {
    case 0:
        switch (pEm->mRno2) {
        case 0:
            pEm->com_wep_ex_motion_set(4, 111);
            break;
        case 1:
            tbl_no = 1;
            break;
        case 2:
            tbl_no = 7;
            break;
        case 4:
            tbl_no = 8;
            break;
        case 3:
            tbl_no = 9;
            break;
        case 5:
            tbl_no = 2;
            break;
        case 10:
            tbl_no = 0;
            break;
        case 11:
            tbl_no = 3;
            break;
        case 14:
            tbl_no = 4;
            break;
        case 13:
            tbl_no = 5;
            break;
        case 12:
            tbl_no = 6;
            break;
        }
        mot_tbl = &DAT_00484b90[tbl_no];
        pEm->mCondition |= mot_tbl->mCondition;
        pEm->mpMotion->motion_set(mot_tbl->mNo | (mot_tbl->mNo_hi << 8), mot_tbl->mBlend);
        pEm->mAct_rno++;
        break;
    case 1:
        if (pEm->mpMotion->end_check(0))
            pEm->mEmnpc_rno1 = 1;
        break;
    }
    if (pEm->mpTarget)
        pEm->em_com_attack_horming(pEm->mpTarget, 64);
}

#endif
