// Recovered from com_damage.cpp: Com_damage_decius_mount_punch at 0x1bcd00, 1056 bytes.
// group3 clean C

#ifndef RECOVERED_COM_DAMAGE_DECIUS_MOUNT_PUNCH_CPP
#define RECOVERED_COM_DAMAGE_DECIUS_MOUNT_PUNCH_CPP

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
    char pad1[0x90 - 0x38];
    float m90[4];
    char pad1b[0xb2 - 0xa0];
    short mB2;
    char pad2[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad3[0x270 - 0x220];
    short m270;
    short m272;
    char pad3b[0x584 - 0x274];
    classCHARACTER *m584;
    char pad4[0x665 - 0x588];
    signed char m665;
    short m666;
    signed char m668;
};

extern float DAT_00437c80[];
extern "C" void Dir_move__FPsss(short *, short, short);
extern "C" void Dir_move_diff__FPsssi(short *, short, short, int);
extern "C" int Pl_pad_input_check__FP11classPLAYER(classCHARACTER *);
extern "C" void hold_pos_move__14classCHARACTERFP14classOBJ_MODELPfiiiUc(classCHARACTER *, classCHARACTER *, float *, int, int, int, unsigned char);
extern "C" void com_wep_ex_motion_set__14classCHARACTERFii(classCHARACTER *, int, int);
extern "C" unsigned int quick_shot_check__14classCHARACTERFUi(classCHARACTER *, unsigned int);
extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void frame_add_set__18classMOTION_SPLINEFiUi(classMOTION_SPLINE *, int, unsigned int);
extern "C" unsigned int frame_no_get__18classMOTION_SPLINEFUi(classMOTION_SPLINE *, unsigned int);

int Com_damage_decius_mount_punch(classCHARACTER *pCom)
{
    classCHARACTER *pTgt = pCom->m584;
    int ret = 0;

    switch (pCom->m668) {
    case 0:
        pCom->m270 = 250;
        pCom->m272 = 0;
        switch (pCom->m665) {
        case 0:
            hold_pos_move__14classCHARACTERFP14classOBJ_MODELPfiiiUc(pCom, pTgt, DAT_00437c80, 20, 20, 255, 1);
            com_wep_ex_motion_set__14classCHARACTERFii(pCom, 0, 0);
            pCom->mB2 = pTgt->mB2 + 0x800;
            pCom->mpMotion->frame_add_set(883, 64);
            break;
        case 1:
            hold_pos_move__14classCHARACTERFP14classOBJ_MODELPfiiiUc(pCom, pTgt, DAT_00437c80, 20, 20, 255, 1);
            com_wep_ex_motion_set__14classCHARACTERFii(pCom, 4, 13);
            pCom->mB2 = pTgt->mB2 + 0x800;
            pCom->mpMotion->frame_add_set(1020, 64);
            break;
        }
        pCom->m668++;
        break;
    case 1:
        if (pCom->m270 != 0) {
            pCom->m270--;
            if ((quick_shot_check__14classCHARACTERFUi(pCom, 0x60000) & 4) && pCom->m270 > 20) {
                pCom->m270 -= 20;
            }
        }
        if (pCom->m272 < 20) {
            pCom->m272++;
            Dir_move_diff__FPsssi(&pCom->mB2, pTgt->mB2 + 0x800, 60, 10);
        }
        Dir_move__FPsss(&pCom->mB2, pTgt->mB2 + 0x800, 256);
        if (pCom->mpMotion->v1(0) != 0) {
            if (pCom->m270 != 0) {
                frame_add_set__18classMOTION_SPLINEFiUi(pCom->mpMotion, 0, 0);
                pCom->m665 = 16;
                pCom->m668 = 10;
                pCom->m270 += 180;
            } else {
                frame_add_set__18classMOTION_SPLINEFiUi(pCom->mpMotion, 0, 0);
                pCom->m665 = 17;
                pCom->m668 = 20;
            }
        }
        break;
    case 10:
        pCom->mpMotion->frame_add_set(932, 64);
        pCom->m668++;
    case 11:
        pCom->mpMotion->v1(0);
        if (pCom->m270 > 0) {
            pCom->m270--;
            short d = Pl_pad_input_check__FP11classPLAYER(pCom) * 10 + 1;
            pCom->m270 -= d;
        } else {
            frame_add_set__18classMOTION_SPLINEFiUi(pCom->mpMotion, 0, 0);
            pCom->m665 = 17;
            pCom->m668 = 20;
        }
        break;
    case 20:
        com_wep_ex_motion_set__14classCHARACTERFii(pCom, 4, 13);
        pCom->mpMotion->frame_add_set(1023, 64);
        pCom->m668++;
    case 21:
        if (frame_no_get__18classMOTION_SPLINEFUi(pCom->mpMotion, 0) > 24) {
            se_call__FUiUiPfUiScUc(0x182f0600, (unsigned int)pCom, pCom->m90, 0, 0, 0);
            pCom->m668++;
        }
    case 22:
        if (frame_no_get__18classMOTION_SPLINEFUi(pCom->mpMotion, 0) > 67) {
            se_call__FUiUiPfUiScUc(0x1b2f0600, (unsigned int)pCom, pCom->m90, 0, 0, 0);
            pCom->m668++;
        }
    case 23:
        if (pCom->mpMotion->v1(0) != 0) {
            ret = 1;
        }
        break;
    }
    pCom->m30 |= 0x80;
    return ret;
}

#endif
