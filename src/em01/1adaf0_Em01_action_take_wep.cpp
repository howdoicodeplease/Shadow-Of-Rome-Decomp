// Recovered from em01.cpp: Em01_action_take_wep at 0x1adaf0, 512 bytes.
// group3 clean C

#ifndef RECOVERED_EM01_ACTION_TAKE_WEP_CPP
#define RECOVERED_EM01_ACTION_TAKE_WEP_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void motion_set(int frame, unsigned int blend);
    void frame_add_set(int add, unsigned int work_attr);
};

struct EM_ATCK_DATA {
    unsigned char _pad_0[0x39];
    unsigned char m39;
};

struct WEP_INFO {
    unsigned long mAttr;
};

class classWEAPON {
public:
    unsigned char _pad_0[0x4e8];
    unsigned long m4e8;
};

class classCHARACTER {
public:
    unsigned char _pad_0[32];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x1f4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x51c - 0x220];
    classWEAPON *mpWeapon[2];       // +0x51c
    unsigned char _pad_524[0x750 - 0x524];
    short mNeck_adj_flag;           // +0x750
    void com_wep_ex_motion_set(int, int);
    classWEAPON *weapon_equip(int, int, int, int, float (*)[4], int);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    void motion_adj_neck_dir(int);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

class classEM_CTRLCODE {
public:
    void thread_mask(int);
};

class classEM_CONTROLLER : public classEM_CTRLCODE {
public:
    unsigned char _pad_0[1585];
    unsigned char mTask_rno1;       // +0x631
    unsigned char _pad_632[0xb54 - 0x632];
    EM_ATCK_DATA *mpAtck;           // +0xb54
};

extern unsigned char DAT_004b0b40[] __attribute__((section(".sdata")));
extern WEP_INFO DAT_00434570[];
void Human_action_end(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);

void Em01_action_take_wep(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    int hand;

    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->com_wep_ex_motion_set(0, 0);
        pEm->mpMotion->motion_set(2570, 64);
        pCtrl->thread_mask(0);
        pEm->motion_adj_neck_dir(-1);
        pEm->mNeck_adj_flag = 1;
        pCtrl->mTask_rno1++;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            int id = DAT_004b0b40[pCtrl->mpAtck->m39];
            switch (DAT_00434570[id].mAttr & 3) {
            case 1:
            case 3:
                hand = 0;
                break;
            case 2:
                if (pEm->mpWeapon[0] != 0 && (pEm->mpWeapon[0]->m4e8 & 3) == 3) {
                    hand = -1;
                } else {
                    hand = 1;
                }
                break;
            default:
                hand = -1;
                break;
            }
            if (hand != -1 && pEm->mpWeapon[hand] == 0) {
                pEm->weapon_equip(id, 0, 0, hand, 0, -1);
            }
            pEm->mpMotion->motion_set(2571, 64);
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->frame_add_set(0, 0);
            pCtrl->mTask_rno1++;
            Human_action_end(pEm, pCtrl);
        }
        break;
    }
    pEm->mCondition |= 1;
}

#endif
