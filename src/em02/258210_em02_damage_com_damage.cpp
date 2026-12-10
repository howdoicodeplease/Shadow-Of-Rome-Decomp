// Recovered from em02.cpp: em02_damage_com_damage at 0x258210, 308 bytes.
// sibling clone of em01_damage_com_damage; damage_quit(pEm,1) + ctrl_resume

#ifndef RECOVERED_EM02_DAMAGE_COM_DAMAGE_CPP
#define RECOVERED_EM02_DAMAGE_COM_DAMAGE_CPP

// Sibling clone of em01_damage_com_damage (0x1aa950) onto em02_damage_com_damage (0x258210) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from em01.cpp: em02_damage_com_damage at 0x1aa950, 284 bytes.
// em02_damage_com_damage matched (group2)

#ifndef RECOVERED_EM01_DAMAGE_COM_DAMAGE_CPP
#define RECOVERED_EM01_DAMAGE_COM_DAMAGE_CPP

// em02_damage_com_damage at 0x1aa950 (em01.cpp).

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
    unsigned char _pad_4ce[0x66c - 0x4ce];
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
extern "C" void damage_quit(classEMNPC_EX *, int);
extern "C" void ctrl_resume(classEM_CONTROLLER *);
extern "C" int Human_wep_action_move(classEMNPC_EX *, classEM_CONTROLLER *);

void em02_damage_com_damage(classEMNPC_EX * pEm)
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
                *(unsigned int *)&pEm->mEmnpc_rno0 = 3;
            } else if ((hand = Human_wep_hand_check(pEm, pCtrl)) != 0) {
                Human_wep_hand_init(pEm, pCtrl, hand - 1);
                pEm->mEmnpc_rno1 = 1;
            } else {
                damage_quit(pEm, 1);
                ctrl_resume(pCtrl);
            }
        }
        break;
    case 1:
        if (Human_wep_action_move(pEm, pCtrl)) {
            damage_quit(pEm, 1);
                ctrl_resume(pCtrl);
        }
        break;
    }
}

#endif

#endif
