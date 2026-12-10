// Recovered from em03.cpp: em03_damage_com_damage at 0x34c2b0, 332 bytes.
// big10 clean C

// Recovered from em03.cpp: em03_damage_com_damage at 0x34c2b0, 332 bytes.

#ifndef RECOVERED_EM03_DAMAGE_COM_DAMAGE_CPP
#define RECOVERED_EM03_DAMAGE_COM_DAMAGE_CPP


class classCHARACTER;
class classMOTION_SPLINE;
class classEM_CONTROLLER;

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x21c];
    classMOTION_SPLINE * mpMotion;  // +0x21c
    unsigned char _pad_220[0x382 - 0x220];
    short mLife;                    // +0x382
    unsigned char _pad_384[0x4cd - 0x384];
    unsigned char m4cd;             // +0x4cd
    unsigned char _pad_4ce[0x4e3 - 0x4ce];
    unsigned char m4e3;             // +0x4e3
    unsigned char _pad_4e4[0x66c - 0x4e4];
    signed char m66c;               // +0x66c
    unsigned char _pad_66d[0x738 - 0x66d];
    unsigned char mEmnpc_rno0;      // +0x738
    unsigned char mEmnpc_rno1;      // +0x739
    unsigned char _pad_73a[0xa00 - 0x73a];
    classEM_CONTROLLER * mpCtrl;    // +0xa00
};

extern "C" int Human_down_attack_trg_check(classEMNPC_EX *);
extern "C" int com_damage_move(classCHARACTER *);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" int Human_wep_hand_check(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void Human_wep_hand_init(classEMNPC_EX *, classEM_CONTROLLER *, int);
extern "C" void Human_damage_quit(classEMNPC_EX *);
extern "C" int Human_wep_action_move(classEMNPC_EX *, classEM_CONTROLLER *);

void em03_damage_com_damage(classEMNPC_EX * pEm)
{
    classEM_CONTROLLER * pCtrl;
    int hand;

    pCtrl = pEm->mpCtrl;
    switch (pEm->mEmnpc_rno1) {
    case 0:
        if (pEm->m66c && Human_down_attack_trg_check(pEm)) {
            pEm->m66c |= 0x80;
        }
        if (com_damage_move((classCHARACTER *)pEm)) {
            frame_add_set(pEm->mpMotion, 0, 0);
            pEm->m4cd = 0;
            if (pEm->mLife >= 0 && pEm->m66c == 2) {
                switch (pEm->m4e3) {
                case 97:
                    *(unsigned int *)&pEm->mEmnpc_rno0 = 3;
                    break;
                default:
                    *(unsigned int *)&pEm->mEmnpc_rno0 = 2;
                    break;
                }
                return;
            } else if ((hand = Human_wep_hand_check(pEm, pCtrl)) != 0) {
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
