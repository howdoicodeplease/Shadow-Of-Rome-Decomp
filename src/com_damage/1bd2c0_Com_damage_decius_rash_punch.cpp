// Recovered from com_damage.cpp: Com_damage_decius_rash_punch at 0x1bd2c0, 520 bytes.

#ifndef RECOVERED_COM_DAMAGE_DECIUS_RASH_PUNCH_CPP
#define RECOVERED_COM_DAMAGE_DECIUS_RASH_PUNCH_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classCHARACTER {
public:
    char pad0[0x30];
    unsigned long long m30;
    char pad1[0xb2 - 0x38];
    short mB2;
    char pad2[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad3[0x270 - 0x220];
    short m270;
    short m272;
    char pad4[0x468 - 0x274];
    unsigned short m468;
    char pad5[0x584 - 0x46a];
    classCHARACTER *m584;
    char pad6[0x665 - 0x588];
    signed char m665;
    char pad7[0x668 - 0x666];
    signed char m668;
};

extern float DAT_00437c60[];
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" int Dir_move(short *pDir, short tgt_dir, short add_dir);
extern "C" void hold_pos_move(classCHARACTER *, classCHARACTER *, float *,
                              int, int, int, unsigned char);

int Com_damage_decius_rash_punch(classCHARACTER *pCom)
{
    classCHARACTER *target = pCom->m584;
    int ret = 0;
    switch (pCom->m668) {
    case 0:
        pCom->mpMotion->frame_add_set(2730, 64);
        pCom->m668++;
        pCom->m270 = 180;
        pCom->m272 = 0;
        break;
    case 1:
        switch (pCom->m665) {
        case 0:
        case 1:
            if (pCom->m270 != 0) {
                pCom->m270--;
                Dir_move(&pCom->mB2, target->mB2 + 2048, 256);
                hold_pos_move(pCom, target, DAT_00437c60, 2, 1, 255, 1);
                if (pCom->mpMotion->v1(0) != 0) {
                    com_wep_ex_motion_set(pCom, 0, 0);
                    pCom->mpMotion->frame_add_set(2730, 64);
                }
            } else {
                ret = 1;
            }
            if (pCom->m272 != 0)
                pCom->m272--;
            else
                pCom->m665 = 1;
            break;
        case 16:
            com_wep_ex_motion_set(pCom, 4, 112);
            pCom->mpMotion->frame_add_set(0x30348, 64);
            pCom->mB2 = (pCom->m468 + 2048) & 0xfff;
            hold_pos_move(pCom, target, DAT_00437c60, 1, 1, 255, 1);
            pCom->m270 = 180;
            pCom->m272 = 200;
            pCom->m665 = 0;
            break;
        }
        break;
    }
    pCom->m30 |= 0x80;
    return ret;
}

#endif
