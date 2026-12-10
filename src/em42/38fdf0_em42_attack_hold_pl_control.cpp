// Recovered from em42.cpp: em42_attack_hold_pl_control at 0x38fdf0, 444 bytes.
// exact

#ifndef RECOVERED_EM42_ATTACK_HOLD_PL_CONTROL_CPP
#define RECOVERED_EM42_ATTACK_HOLD_PL_CONTROL_CPP

class classMOTION_SPLINE {
public:
    unsigned int motion_no_get(unsigned int);
};

struct EM42_FREE {
    char pad0[0xa];
    short m0a;
};

class classPLAYER {
public:
    char pad0[0x382];
    short m382;
};

class classEMNPC_CORE {
public:
    char pad0[0x21c];
    classMOTION_SPLINE *mpMotion;
    char pad220[0x9a0 - 0x220];
    EM42_FREE mFw;
};

class classCHARACTER {
public:
    char pad0[0x16];
    unsigned char mRno2;
    char pad17[0x584 - 0x17];
    classEMNPC_CORE *mpEle;
    char pad588[0x665 - 0x588];
    signed char m665;
    void com_damage_init(int, int, int, int, signed char);
    int com_damage_move();
    void quick_shot_init(short, short);
    unsigned int quick_shot_check(unsigned int);
    void aux_control_end(int);
};

class classWORK_MAN {
public:
    classPLAYER *get_pl_work_adr(int, float (*)[4]);
};

extern classWORK_MAN DAT_004e69e0;

unsigned int em42_attack_hold_pl_control(classCHARACTER *pCom)
{
    classPLAYER *pPl;
    classEMNPC_CORE *pEle;
    EM42_FREE *pFw;
    int flag;

    pPl = DAT_004e69e0.get_pl_work_adr(0, 0);
    pEle = pCom->mpEle;
    pFw = &pEle->mFw;
    switch (pCom->mRno2) {
    case 0:
        pCom->mRno2++;
        pCom->com_damage_init(76, 0, 0, 0, 0);
    case 1:
        switch (pCom->m665) {
        case 0:
            if ((unsigned char)pEle->mpMotion->motion_no_get(0) == 22) {
                pCom->m665 = 1;
                pCom->quick_shot_init(180, 4);
            }
            break;
        case 1:
            if (pPl->m382 < 0) {
                pCom->m665 = 3;
                pFw->m0a = -1;
            } else {
                flag = pCom->quick_shot_check(0x60000) & 3;
                switch (flag) {
                case 1:
                    pCom->m665 = 2;
                    pFw->m0a = 1;
                    break;
                case 2:
                    pCom->m665 = 3;
                    pFw->m0a = -1;
                    break;
                }
            }
            break;
        case 2:
        case 3:
            break;
        }
        if (pCom->com_damage_move()) {
            pCom->aux_control_end(pCom->m665 != 2);
            return 1;
        }
        break;
    }
    return 0;
}

#endif
