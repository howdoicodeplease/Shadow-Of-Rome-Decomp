// Recovered from com_damage.cpp: Com_damage_tiger_normal_bite at 0x1bda90, 1208 bytes.
// group3 clean C

#ifndef RECOVERED_COM_DAMAGE_TIGER_NORMAL_BITE_CPP
#define RECOVERED_COM_DAMAGE_TIGER_NORMAL_BITE_CPP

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
    char pad2[0xe0 - 0xb4];
    char *mE0;
    char pad2b[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion;
    char pad3[0x584 - 0x220];
    classCHARACTER *m584;
    char pad4[0x665 - 0x588];
    signed char m665;
    short m666;
    signed char m668;
};

extern float DAT_00437bf0[];
extern float DAT_00437c00[];
extern float DAT_00437c10[];
extern "C" void Dir_move__FPsss(short *, short, short);
extern "C" void Pl_life_set__FP11classPLAYERii(classCHARACTER *, int, int);
extern "C" int hold_pos_dist_check__14classCHARACTERFP14classOBJ_MODELPff(classCHARACTER *, classCHARACTER *, float *, float);
extern "C" void hold_pos_move__14classCHARACTERFP14classOBJ_MODELPfiiiUc(classCHARACTER *, classCHARACTER *, float *, int, int, int, unsigned char);
extern "C" void com_wep_ex_motion_set__14classCHARACTERFii(classCHARACTER *, int, int);
extern "C" void com_damage_change__14classCHARACTERFiii(classCHARACTER *, int, int, int);
extern "C" unsigned int quick_shot_check__14classCHARACTERFUi(classCHARACTER *, unsigned int);
extern "C" void quick_shot_init__14classCHARACTERFss(classCHARACTER *, short, short);
extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void frame_add_set__18classMOTION_SPLINEFiUi(classMOTION_SPLINE *, int, unsigned int);
extern "C" unsigned int frame_no_get__18classMOTION_SPLINEFUi(classMOTION_SPLINE *, unsigned int);
extern "C" void move_sub_rotate_y__18classMOTION_SPLINEFsUi(classMOTION_SPLINE *, short, unsigned int);
extern "C" void null_dir_y_hosei__18classMOTION_SPLINEFs(classMOTION_SPLINE *, short);
extern "C" void Set_SOR_blood__FP14classCHARACTERP11classWEAPONUiPfUs(classCHARACTER *, void *, unsigned int, float *, unsigned short);

int Com_damage_tiger_normal_bite(classCHARACTER *pCom)
{
    classCHARACTER *pTgt = pCom->m584;
    int ret = 0;

    switch (pCom->m668) {
    case 0:
        frame_add_set__18classMOTION_SPLINEFiUi(pCom->mpMotion, 0, 0);
        quick_shot_init__14classCHARACTERFss(pCom, 120, 8);
        pCom->m668++;
    case 1:
        if (pCom->m665 == 1) {
            hold_pos_move__14classCHARACTERFP14classOBJ_MODELPfiiiUc(pCom, pTgt, DAT_00437bf0, 1, 1, 255, 1);
            com_wep_ex_motion_set__14classCHARACTERFii(pCom, 4, 13);
            pCom->mpMotion->frame_add_set(1017, 64);
            pCom->m668 = 10;
            Set_SOR_blood__FP14classCHARACTERP11classWEAPONUiPfUs(pCom, 0, 25, (float *)(pCom->mE0 + 0x1b0), 0xffff);
        }
        break;
    case 10:
        Dir_move__FPsss(&pCom->mB2, pTgt->mB2 + 0x800, 256);
        if (pCom->mpMotion->v1(0) != 0 ||
            hold_pos_dist_check__14classCHARACTERFP14classOBJ_MODELPff(pCom, pTgt, DAT_00437bf0, 18.0f) == 0) {
            hold_pos_move__14classCHARACTERFP14classOBJ_MODELPfiiiUc(pCom, pTgt, DAT_00437bf0, 1, 1, 255, 1);
        }
        switch (frame_no_get__18classMOTION_SPLINEFUi(pCom->mpMotion, 0)) {
        case 54:
            se_call__FUiUiPfUiScUc(0x500050c, (unsigned int)pCom, pCom->m90, 0, 0, 0);
        case 16:
            Set_SOR_blood__FP14classCHARACTERP11classWEAPONUiPfUs(pCom, 0, 24, (float *)(pCom->mE0 + 0x1b0), 0xffff);
            se_call__FUiUiPfUiScUc(0xf400900, (unsigned int)pTgt, pTgt->m90, 0, 0, 0);
        }
        switch (quick_shot_check__14classCHARACTERFUi(pCom, 0x60000) & 3) {
        case 1:
            frame_add_set__18classMOTION_SPLINEFiUi(pCom->mpMotion, 0, 0);
            pCom->m665 = 16;
            pCom->m668 = 20;
            break;
        case 2:
            frame_add_set__18classMOTION_SPLINEFiUi(pCom->mpMotion, 0, 0);
            pCom->m665 = 17;
            pCom->m668 = 30;
            break;
        }
        break;
    case 20:
        hold_pos_move__14classCHARACTERFP14classOBJ_MODELPfiiiUc(pCom, pTgt, DAT_00437c00, 1, 1, 255, 1);
        com_wep_ex_motion_set__14classCHARACTERFii(pCom, 4, 13);
        pCom->mpMotion->frame_add_set(1018, 64);
        pCom->m668++;
        break;
    case 21:
        Dir_move__FPsss(&pCom->mB2, pTgt->mB2 + 0x800, 256);
        if (pCom->mpMotion->v1(0) != 0) {
            frame_add_set__18classMOTION_SPLINEFiUi(pCom->mpMotion, 0, 0);
            ret = 1;
        }
        break;
    case 30:
        if (pCom->m665 == 32) {
            hold_pos_move__14classCHARACTERFP14classOBJ_MODELPfiiiUc(pCom, pTgt, DAT_00437c10, 1, 1, 255, 1);
            com_wep_ex_motion_set__14classCHARACTERFii(pCom, 4, 13);
            pCom->mpMotion->frame_add_set(1019, 64);
            pCom->m668++;
        }
        break;
    case 31:
        if (frame_no_get__18classMOTION_SPLINEFUi(pCom->mpMotion, 0) >= 71) {
            Pl_life_set__FP11classPLAYERii(pCom, -400, 0);
            pCom->m668++;
        }
    case 32:
        Dir_move__FPsss(&pCom->mB2, pTgt->mB2 + 0x800, 256);
        if (pCom->mpMotion->v1(0) != 0) {
            null_dir_y_hosei__18classMOTION_SPLINEFs(pCom->mpMotion, (pCom->mB2 + 1600) & 0xfff);
            move_sub_rotate_y__18classMOTION_SPLINEFsUi(pCom->mpMotion, 1600, 0);
            pCom->mpMotion->frame_add_set(0xfff0074, 0x40000);
            com_damage_change__14classCHARACTERFiii(pCom, 2, 4, 54);
            pCom->m665 = 0;
            pCom->m666 = 60;
        }
        break;
    }
    pCom->m30 |= 0x80;
    return ret;
}

#endif
