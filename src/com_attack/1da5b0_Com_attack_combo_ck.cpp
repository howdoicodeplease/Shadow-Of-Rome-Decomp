// Recovered from com_attack.cpp: Com_attack_combo_ck at 0x1da5b0, 420 bytes.
// group1 clean C

#ifndef RECOVERED_COM_ATTACK_COMBO_CK_CPP
#define RECOVERED_COM_ATTACK_COMBO_CK_CPP

// Recovered from com_attack.cpp: Com_attack_combo_ck at 0x1da5b0, 420 bytes.
// Combo input check for an attack. Needs the given joint's hit work (or
// jnt_no < 0) and the motion past check_frame. The player (+0x1 == 0)
// buffers the attack button pressed (1, 2 or 3 at +0x6c6) and fires once
// past start_frame with the same button; an enemy takes its control code
// from em_ctrl_no and fires on button 0x20000 past start_frame.

class classMOTION_SPLINE {
public:
    unsigned int frame_no_get(unsigned int no);
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char mEm_flag;             // +0x1
    unsigned char _pad_2[0x21c - 2];
    classMOTION_SPLINE *mpMotion;       // +0x21c
    unsigned char _pad_220[0x51c - 0x220];
    void *mpHit[32];                    // +0x51c
    unsigned char _pad_59c[0x630 - 0x59c];
    unsigned int mPad_trg;              // +0x630
    unsigned char _pad_634[0x64f - 0x634];
    signed char mEm_ctrl_no;            // +0x64f
    unsigned char _pad_650[0x6c6 - 0x650];
    unsigned char mCombo_key;           // +0x6c6
};

int Com_attack_combo_ck(classCHARACTER *pCom, int jnt_no, unsigned int pad_data, int check_frame, int start_frame, int em_ctrl_no)
{
    int frame = pCom->mpMotion->frame_no_get(0);

    if (jnt_no >= 0 && pCom->mpHit[jnt_no] == 0) {
        return 0;
    }
    if (frame < check_frame) {
        return 0;
    }
    if (pCom->mEm_flag == 0) {
        if (pCom->mPad_trg & pad_data) {
            if (pad_data == 0x20000) {
                pCom->mCombo_key = 1;
            } else if (pad_data == 0x40000) {
                pCom->mCombo_key = 2;
            } else if (pad_data == 0x200000) {
                pCom->mCombo_key = 3;
            }
        }
        if (frame >= start_frame) {
            if ((pCom->mCombo_key == 1 && pad_data == 0x20000) ||
                (pCom->mCombo_key == 2 && pad_data == 0x40000) ||
                (pCom->mCombo_key == 3 && pad_data == 0x200000)) {
                pCom->mCombo_key = 0;
                return 1;
            }
        }
    } else {
        if (em_ctrl_no > 0) {
            pCom->mEm_ctrl_no = em_ctrl_no;
        }
        if ((pCom->mPad_trg & 0x20000) && frame >= start_frame) {
            return 1;
        }
    }
    return 0;
}

#endif
