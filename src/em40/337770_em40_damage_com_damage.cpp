// Recovered from em40.cpp: em40_damage_com_damage at 0x337770, 216 bytes.
// big10 clean C

#ifndef RECOVERED_EM40_DAMAGE_COM_DAMAGE_CPP
#define RECOVERED_EM40_DAMAGE_COM_DAMAGE_CPP

// Recovered from em40.cpp: em40_damage_com_damage at 0x337770.
#ifndef RECOVERED_em40_damage_com_damage_CPP
#define RECOVERED_em40_damage_com_damage_CPP

class classCHARACTER;
class classMOTION_SPLINE;
class classEM_CONTROLLER;

struct EM40_FREE {
    unsigned char _pad_0[0x10];
    unsigned char m10;              // +0x10
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x21c];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x4cd - 0x220];
    unsigned char m4cd;             // +0x4cd
    unsigned char _pad_4ce[0x739 - 0x4ce];
    unsigned char mEmnpc_rno1;      // +0x739
    unsigned char _pad_73a[0x9a0 - 0x73a];
    EM40_FREE mFree;                // +0x9a0
    unsigned char _pad_9b1[0xa00 - 0x9b1];
    classEM_CONTROLLER *mpCtrl;     // +0xa00
};

extern "C" int com_damage_move(classCHARACTER *);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" int Human_wep_hand_check(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void Human_wep_hand_init(classEMNPC_EX *, classEM_CONTROLLER *, int);
extern "C" void Human_damage_quit(classEMNPC_EX *);
extern "C" int Human_wep_action_move(classEMNPC_EX *, classEM_CONTROLLER *);

void em40_damage_com_damage(classEMNPC_EX *pEm)
{
    classEM_CONTROLLER *pCtrl;
    EM40_FREE *pFree;
    int hand;

    pCtrl = pEm->mpCtrl;
    pFree = &pEm->mFree;
    switch (pEm->mEmnpc_rno1) {
    case 0:
        if (com_damage_move((classCHARACTER *)pEm)) {
            frame_add_set(pEm->mpMotion, 0, 0);
            pFree->m10 = 0;
            pEm->m4cd = 0;
            if ((hand = Human_wep_hand_check(pEm, pCtrl)) != 0) {
                Human_wep_hand_init(pEm, pCtrl, hand - 1);
                pEm->mEmnpc_rno1 = 1;
            } else {
                Human_damage_quit(pEm);
            }
        }
        break;
    case 1:
        if (Human_wep_action_move(pEm, pCtrl)) {
            Human_damage_quit(pEm);
        }
        break;
    }
}

#endif

#endif
