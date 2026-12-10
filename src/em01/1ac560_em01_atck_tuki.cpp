// Recovered from em01.cpp: em01_atck_tuki at 0x1ac560, 388 bytes.
// em01_atck_tuki

#ifndef RECOVERED_EM01_ATCK_TUKI_CPP
#define RECOVERED_EM01_ATCK_TUKI_CPP

class classMOTION_SPLINE {
public:
    void frame_add_set(int, unsigned int);
};
class classWORK {
public:
    char pad0[0x38];
    unsigned char m38;
};
class classEM_CTRLCODE {
public:
    void thread_mask(int);
};
class classEM_CONTROLLER : public classEM_CTRLCODE {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    unsigned char m632;
    char pad1[0xb54 - 0x633];
    classWORK *mB54;
};
class classEMNPC_CORE {
public:
    char pad0[0x21c];
    classMOTION_SPLINE *mpMotion;
    char pad1[0x51c - 0x220];
    int m51c;
    void em_com_attack_ctrl_init(int, int, int);
    void em_com_attack_prepare();
    int em_com_attack_ctrl();
};
class classEMNPC_EX : public classEMNPC_CORE {
};
class classENEMY_MAN {
public:
    void atck_disable_entry(classEMNPC_CORE *, int, int);
};
extern classENEMY_MAN DAT_004e7ce0;
int Human_wep_attack_possible_check(classEMNPC_EX *, classEM_CONTROLLER *, int);
void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);

void em01_atck_tuki(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    if (pCtrl->mB54->m38 - 0x80 < 16) {
        if (pEm->m51c) {
            if (!Human_wep_attack_possible_check(pEm, pCtrl, 0))
                return;
        }
    } else {
        if (!Human_wep_attack_possible_check(pEm, pCtrl, 1))
            return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        if (pCtrl->mB54->m38 - 0x80 < 16) {
            if (!pEm->m51c)
                pEm->em_com_attack_ctrl_init(14, 0, 0);
            else
                pEm->em_com_attack_ctrl_init(14, 1, 0);
        } else {
            pEm->em_com_attack_ctrl_init(14, 2, 0);
        }
        DAT_004e7ce0.atck_disable_entry(pEm, 1, 180);
        pCtrl->thread_mask(0);
        pCtrl->mTask_rno1++;
        pCtrl->m632 = 0;
    case 1:
        pEm->em_com_attack_prepare();
        if (pEm->em_com_attack_ctrl()) {
            pEm->mpMotion->frame_add_set(0, 0);
            Human_action_end(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
    default:
        goto done;
    }
done:;
}

#endif
