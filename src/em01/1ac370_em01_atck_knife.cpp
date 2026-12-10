// Recovered from em01.cpp: em01_atck_knife at 0x1ac370, 488 bytes.
// exact; sibling of em01_atck_tuki

#ifndef RECOVERED_EM01_ATCK_KNIFE_CPP
#define RECOVERED_EM01_ATCK_KNIFE_CPP

class classMOTION_SPLINE {
public:
    void frame_add_set(int, unsigned int);
    unsigned int frame_no_get(unsigned int);
};
class classWORK {
public:
    char pad0[0x38];
    unsigned char m38;
    unsigned char m39;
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
    char pad220[0x270 - 0x220];
    short m270;
    char pad1[0x51c - 0x272];
    int m51c;
    char pad520[0x64f - 0x520];
    signed char m64f;
    char pad650[0x71d - 0x650];
    unsigned char m71d;
    void em_com_attack_ctrl_init(int, int, int);
    void em_com_attack_prepare();
    int em_com_attack_ctrl();
};
class classEMNPC_EX : public classEMNPC_CORE {
};
class classENEMY_MAN {
public:
    void atck_disable_entry(classEMNPC_CORE *, int, int);
    void atck_disable_time_add(classEMNPC_CORE *, int);
};
extern classENEMY_MAN DAT_004e7ce0;
int Human_wep_attack_possible_check(classEMNPC_EX *, classEM_CONTROLLER *, int);
void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);

void em01_atck_knife(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    int type;
    int flag;

    type = pCtrl->mB54->m39;
    if (!Human_wep_attack_possible_check(pEm, pCtrl, 1))
        return;
    switch (pCtrl->mTask_rno1) {
    case 0:
        if (!type)
            pEm->m270 = 3;
        else
            pEm->m270 = type;
        pCtrl->mTask_rno1++;
    case 1:
        pEm->em_com_attack_ctrl_init(18, 0, 0);
        DAT_004e7ce0.atck_disable_entry(pEm, 0, 60);
        pCtrl->thread_mask(0);
        pCtrl->mTask_rno1++;
    case 2:
        if (pEm->m64f && pEm->mpMotion->frame_no_get(0) > 24) {
            flag = 0;
            if (!type) {
                if (pEm->m71d & 0xf0)
                    flag = 1;
            } else {
                flag = 1;
            }
            if (flag) {
                if (--pEm->m270) {
                    pEm->em_com_attack_ctrl_init(18, 0, 0);
                    DAT_004e7ce0.atck_disable_time_add(pEm, 30);
                    pEm->m71d &= 0xcf;
                } else {
                    pCtrl->mTask_rno1 = 3;
                }
            }
        }
    case 3:
        pEm->em_com_attack_prepare();
        if (pEm->em_com_attack_ctrl()) {
            pEm->mpMotion->frame_add_set(0, 0);
            Human_action_end(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    case 4:
        break;
    }
}

#endif
