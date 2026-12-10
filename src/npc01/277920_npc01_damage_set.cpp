// Recovered from npc01.cpp: npc01_damage_set at 0x277920, 744 bytes.
// group3 clean C

#ifndef RECOVERED_NPC01_DAMAGE_SET_CPP
#define RECOVERED_NPC01_DAMAGE_SET_CPP

class classEM_CONTROLLER;
class classOBJ_MODEL;

struct WEP { unsigned char m0, m1, mNo; };
struct classCHARACTER {
    unsigned char _pad[0x520];
    WEP *mpWep; // +0x520
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition;     // +0x30
    unsigned long mCondition_old; // +0x38
    unsigned char _pad_40[0xa0];
    void *mpOm;                   // +0xe0
    unsigned char _pad_e4[0x384];
    unsigned short mDamage_dir;   // +0x468
    unsigned char _pad_46a[0x1a];
    classCHARACTER *mpHold;       // +0x484
    unsigned char _pad_488[4];
    signed char mHold_damage_flag; // +0x48c
    unsigned char _pad_48d[0x291];
    unsigned char mDie_flag;      // +0x71e
    unsigned char _pad_71f[0x14];
    signed char mDamage_blood_type; // +0x733
    unsigned char _pad_734[4];
    int mEmnpc_rno0;              // +0x738
    unsigned char _pad_73c[0x268];
    unsigned char m9a4;           // +0x9a4
    unsigned char _pad_9a5[0x5b];
    classEM_CONTROLLER *mpController; // +0xa00
};

extern "C" void Human_damage_set_prepare(classEMNPC_EX *);
extern "C" int Dir_base_get(void *, int);
extern "C" int sys_call_thread_exec(classEM_CONTROLLER *, int);
extern "C" int aux_control_start(classCHARACTER *, classOBJ_MODEL *, void *, unsigned int, unsigned int);
extern "C" void Com_attack_aux_control(void);

int npc01_damage_set(classEMNPC_EX *pNpc, int dmg_id)
{
    classEM_CONTROLLER *pCtrl = pNpc->mpController;
    Human_damage_set_prepare(pNpc);
    pNpc->m9a4 = Dir_base_get(pNpc->mpOm, pNpc->mDamage_dir) ^ 1;
    switch (dmg_id) {
    case 0:
        pNpc->mDamage_blood_type = -1;
        if (pNpc->mCondition_old & (8 | (1UL << 32))) return 0;
        pNpc->mEmnpc_rno0 = 1;
        break;
    case 1:
        break;
    case 2:
        pNpc->mDie_flag = 3;
        pNpc->mEmnpc_rno0 = 1;
        break;
    case 3:
        pNpc->mDie_flag = 3;
        break;
    case 4:
        pNpc->mDie_flag = 3;
        break;
    case 5:
        pNpc->mDamage_blood_type = -1;
        if (pNpc->mCondition_old & (8 | (1UL << 32))) return 0;
        pNpc->mDie_flag = 3;
        break;
    case 15:
        pNpc->mDamage_blood_type = -1;
        if (pNpc->mCondition_old & (8 | (1UL << 32))) return 0;
        pNpc->mDie_flag = 3;
        break;
    case 16:
        break;
    case 17:
        sys_call_thread_exec(pCtrl, 3);
        pNpc->mEmnpc_rno0 = 5;
        break;
    case 8:
    case 9:
    case 6:
    case 7:
        break;
    case 10:
        pNpc->mDamage_blood_type = -1;
        pNpc->mEmnpc_rno0 = 1;
        break;
    case 11:
        pNpc->mDamage_blood_type = -1;
        sys_call_thread_exec(pCtrl, 3);
        pNpc->mEmnpc_rno0 = 1;
        break;
    case 12:
        pNpc->mDamage_blood_type = -1;
        pNpc->mEmnpc_rno0 = 1;
        break;
    case 13:
        if ((pNpc->mCondition & (1UL << 32)) || (pNpc->mCondition_old & (1UL << 32))) {
            pNpc->mEmnpc_rno0 = 0x1000003;
            break;
        }
        {
            WEP *pWep = pNpc->mpHold->mpWep;
            if (pWep == 0 || pWep->mNo != 198) {
                pNpc->mHold_damage_flag = 0;
                return 0;
            }
        }
        if (aux_control_start(pNpc->mpHold, (classOBJ_MODEL *)pNpc, (void *)Com_attack_aux_control, 0, 0) < 0) {
            pNpc->mHold_damage_flag = 0;
            return 0;
        }
        pNpc->mEmnpc_rno0 = 2;
        break;
    case 128:
        break;
    }
    return 1;
}

#endif
