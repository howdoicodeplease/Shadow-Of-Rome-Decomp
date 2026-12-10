// Recovered from em_human_func.cpp: Human_move_myself at 0x256160, 288 bytes.
// Human_move_myself

#ifndef RECOVERED_HUMAN_MOVE_MYSELF_CPP
#define RECOVERED_HUMAN_MOVE_MYSELF_CPP

// Human_move_myself  0x256160  (288 bytes)  from em_human_func.cpp
// Like Human_move, but first runs the enemy's own controller program
// (prepare, code execution, after) and updates the lock-on target before
// the move hooks.

class classMOTION_SPLINE {
public:
    int motion_no_get(unsigned int no);
};

struct EMPLOT_INDICATE_AREA_WORK;

struct OBJ_TARGET {
    unsigned char mFlag;            // +0x0
};

class classEM_CTRLCODE {
public:
    void emc_main_exec();
};

class classEM_CONTROLLER : public classEM_CTRLCODE {
public:
    unsigned char _pad_0[0x62c];
    int mTask_no;                   // +0x62c
    unsigned char _pad_630[0x63f - 0x630];
    unsigned char mMyself;          // +0x63f
    unsigned char _pad_640[0x69c - 0x640];
    OBJ_TARGET *mpCharacter_target; // +0x69c
    unsigned char _pad_6a0[0x813 - 0x6a0];
    signed char m813;               // +0x813
    unsigned char _pad_814[0xb98 - 0x814];
    EMPLOT_INDICATE_AREA_WORK *mpIndicate; // +0xb98
    unsigned char _pad_b9c[6];
    short mba2;                     // +0xba2
    void prepare();
    void after();
};

class classEMNPC_EX;
typedef void (*EM_FUNC)(classEMNPC_EX *);
typedef void (*EM_TASK_FUNC)(classEMNPC_EX *, classEM_CONTROLLER *);
typedef void (*EM_MOT_FUNC)(classEMNPC_EX *, unsigned char);

extern EM_TASK_FUNC DAT_00458ff0[];

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x21c];
    classMOTION_SPLINE *mpMot;      // +0x21c
    unsigned char _pad_220[0x514 - 0x220];
    OBJ_TARGET *mpTarget;           // +0x514
    unsigned char _pad_518[0x77a - 0x518];
    signed char m77a;               // +0x77a
    unsigned char _pad_77b[0x7c2 - 0x77b];
    short m7c2;                     // +0x7c2
    unsigned char _pad_7c4[0xa00 - 0x7c4];
    void indicate_attr_set(EMPLOT_INDICATE_AREA_WORK *pWork);
};

class classEMNPC_EX : public classEMNPC_CORE {
public:
    classEM_CONTROLLER *mpCtrl;     // +0xa00
    EM_FUNC mpPre_move;             // +0xa04
    unsigned char _pad_a08[0xa14 - 0xa08];
    EM_FUNC mpMove;                 // +0xa14
    unsigned char _pad_a18[4];
    EM_MOT_FUNC mpMot_func;         // +0xa1c
};

void Human_move_myself(classEMNPC_EX *pEm)
{
    classEM_CONTROLLER *pCtrl;

    pCtrl = pEm->mpCtrl;
    pCtrl->mMyself = 1;
    pCtrl->prepare();
    pCtrl->emc_main_exec();
    pCtrl->after();
    if (pCtrl->mpCharacter_target && !(pCtrl->mpCharacter_target->mFlag & 8))
        pEm->mpTarget = pCtrl->mpCharacter_target;
    else
        pEm->mpTarget = 0;
    pEm->m77a = pCtrl->m813;
    pEm->m7c2 = pCtrl->mba2;
    if (pEm->mpPre_move)
        pEm->mpPre_move(pEm);
    if (!pEm->mpMove) {
        if (pEm->mpCtrl) {
            DAT_00458ff0[pEm->mpCtrl->mTask_no](pEm, pEm->mpCtrl);
            if (pEm->mpMot_func)
                pEm->mpMot_func(pEm, pEm->mpMot->motion_no_get(0));
        }
    } else {
        pEm->mpMove(pEm);
    }
    pEm->indicate_attr_set(pCtrl->mpIndicate);
}

#endif
