// Recovered from em_human_func.cpp: Human_init at 0x2565b0, 476 bytes.
// human enemy init; handler addresses via defsyms; no helpers

// Human_init  0x2565b0  (476 bytes)
// Human enemy setup: installs the human handlers (move, damage, die, talk,
// attack hit, ...), clears the extra hit works and, for a free-standing
// enemy, registers its shared task and creates and initialises its
// controller; a grouped one just links back into its existing controller.

#ifndef RECOVERED_HUMAN_INIT_CPP
#define RECOVERED_HUMAN_INIT_CPP

#include "include/vu0.h"

struct HIT_WORK {
    unsigned char mFlag;
};

class classHIT {
public:
    int mNum;
    HIT_WORK *get_hit_work_adr(int id);
};

class classHEAP {
public:
    void *malloc(unsigned int size, int align);
};

class classWORK_CORE;
class classEMNPC_EX;

class classEM_SHARING {
public:
    unsigned char _pad_0[0x9c];
    classEMNPC_EX *mpEm;            // +0x9c
};

class classEM_SHARING_MAN {
public:
    void entry(classEM_SHARING *pTask);
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x63f];
    unsigned char m63f;             // +0x63f
    unsigned char _pad_640[0x648 - 0x640];
    classEM_SHARING *mpSharing;     // +0x648

    void controller_init();
    void ctrl_env_set(int type, classWORK_CORE *pBody);
    void code_init(unsigned int code);
    void init_pos_set(float *pos, int dir, int area);
};

class classEMNPC_EX {
public:
    unsigned char m0;
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0x10 - 3];
    unsigned char mNo;              // +0x10
    unsigned char _pad_11[0x90 - 0x11];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x430 - 0xb4];
    classHIT mHit;                  // +0x430
    unsigned char _pad_434[0x698 - 0x434];
    void *mpMove_func;              // +0x698
    void *mpDamage_func;            // +0x69c
    void *mpDie_func;               // +0x6a0
    unsigned char _pad_6a4[4];
    void *mpTalk_func;              // +0x6a8
    unsigned char _pad_6ac[0x6b4 - 0x6ac];
    void *mpQuit_func;              // +0x6b4
    void *mpLast_func;              // +0x6b8
    unsigned char _pad_6bc[4];
    void *mpAttack_hit_func;        // +0x6c0
    unsigned char _pad_6c4[4];
    void *mpDamage_set_func;        // +0x6c8
    void *mpCounter_func;           // +0x6cc
    unsigned char _pad_6d0[0x6f9 - 0x6d0];
    signed char mGroup_flag;        // +0x6f9
    unsigned char _pad_6fa[0x710 - 0x6fa];
    unsigned int mFlag;             // +0x710
    unsigned char _pad_714[0x870 - 0x714];
    classEM_SHARING mSharing;       // +0x870
    unsigned char _pad_910[0xa00 - 0x910];
    classEM_CONTROLLER *mpCtrl;     // +0xa00
    unsigned char _pad_a04[4];
    int ma08;                       // +0xa08
    int ma0c;                       // +0xa0c
    int ma10;                       // +0xa10
    int ma14;                       // +0xa14
    int ma18;                       // +0xa18
    int ma1c;                       // +0xa1c
    unsigned char _pad_a20[4];
    int ma24;                       // +0xa24
};

extern classEM_SHARING_MAN DAT_00558540;
extern classHEAP DAT_004bd6c0;
extern unsigned short DAT_004be2e8;

void Human_move(classEMNPC_EX *pEm);
void Human_damage(classEMNPC_EX *pEm);
void Human_die(classEMNPC_EX *pEm);
void Human_talk(classEMNPC_EX *pEm);
int Human_damage_set(classEMNPC_EX *pEm, int dmg_id);
void Human_attack_hit(classEMNPC_EX *pEm);
void Human_last_func(classEMNPC_EX *pEm);
void Human_counterattack_check(classEMNPC_EX *pEm);
void Human_move_myself(classEMNPC_EX *pEm);
void Human_quit_myself(classEMNPC_EX *pEm);

void Human_init(classEMNPC_EX *pEm)
{
    int i;

    pEm->mFlag |= 0x80000;
    pEm->mpMove_func = (void *)Human_move;
    pEm->mpDamage_func = (void *)Human_damage;
    pEm->mpDie_func = (void *)Human_die;
    pEm->mpTalk_func = (void *)Human_talk;
    pEm->mpDamage_set_func = (void *)Human_damage_set;
    pEm->mpAttack_hit_func = (void *)Human_attack_hit;
    pEm->mpLast_func = (void *)Human_last_func;
    pEm->mpCounter_func = (void *)Human_counterattack_check;
    pEm->ma18 = 0;
    pEm->ma1c = 0;
    pEm->ma08 = 0;
    pEm->ma0c = 0;
    pEm->ma10 = 0;
    pEm->ma14 = 0;
    for (i = 1; i < pEm->mHit.mNum; i++) {
        pEm->mHit.get_hit_work_adr(i)->mFlag = 0;
    }
    if (!pEm->mGroup_flag) {
        DAT_00558540.entry(&pEm->mSharing);
        pEm->mpCtrl = (classEM_CONTROLLER *)DAT_004bd6c0.malloc(0xbd0, 16);
        if (pEm->mpCtrl) {
            pEm->mpCtrl->controller_init();
            pEm->mpCtrl->ctrl_env_set(1, (classWORK_CORE *)pEm);
            pEm->mpCtrl->code_init(pEm->mNo | ((pEm->mGroup << 16) | (pEm->mId << 8)));
            pEm->mpCtrl->init_pos_set(pEm->mPos, pEm->mDir_y, DAT_004be2e8);
            pEm->mpCtrl->mpSharing = &pEm->mSharing;
            pEm->mpMove_func = (void *)Human_move_myself;
            pEm->mpQuit_func = (void *)Human_quit_myself;
        }
    } else if (pEm->mpCtrl && pEm->mpCtrl->mpSharing) {
        pEm->mpCtrl->mpSharing->mpEm = pEm;
    }
    if (pEm->mpCtrl) {
        pEm->mpCtrl->m63f = 1;
    }
    pEm->ma24 = 5;
}

#endif
