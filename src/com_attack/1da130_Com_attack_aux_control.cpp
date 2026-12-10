// Recovered from com_attack.cpp: Com_attack_aux_control at 0x1da130, 320 bytes.
// Com_attack_aux_control (rodata 0x49e7e0)

#ifndef RECOVERED_COM_ATTACK_AUX_CONTROL_CPP
#define RECOVERED_COM_ATTACK_AUX_CONTROL_CPP

// Com_attack_aux_control  0x1da130  (320 bytes)  from com_attack.cpp
// Auxiliary-control attack: state 0 starts the attack that matches the aux
// control type; then runs the attack and ends the aux control when it is
// done (returns 1).

class classCHARACTER {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;            // +0x16
    unsigned char _pad_17[0x558 - 0x17];
    unsigned int mAux_type;         // +0x558
    void com_attack_init(int no, int, int);
    int com_attack_move();
    void aux_control_end(int);
};

unsigned int Com_attack_aux_control(classCHARACTER *pCom)
{
    switch (pCom->mRno2) {
    case 0:
        switch (pCom->mAux_type) {
        case 0:
            pCom->com_attack_init(44, 0, 0);
            break;
        case 1:
            pCom->com_attack_init(37, 0, 0);
            break;
        case 2:
            pCom->com_attack_init(38, 0, 0);
            break;
        case 3:
            pCom->com_attack_init(39, 0, 0);
            break;
        case 5:
            pCom->com_attack_init(41, 0, 0);
            break;
        case 6:
            pCom->com_attack_init(42, 0, 0);
            break;
        case 7:
            pCom->com_attack_init(43, 0, 0);
            break;
        }
        pCom->mRno2++;
    case 1:
        if (pCom->com_attack_move()) {
            pCom->aux_control_end(0);
            return 1;
        }
        break;
    }
    return 0;
}

#endif
