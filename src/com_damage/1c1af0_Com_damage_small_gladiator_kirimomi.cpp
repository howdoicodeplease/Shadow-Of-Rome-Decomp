// Recovered from com_damage.cpp: Com_damage_small_gladiator_kirimomi at 0x1c1af0, 1108 bytes.
// group3 clean C

#ifndef RECOVERED_COM_DAMAGE_SMALL_GLADIATOR_KIRIMOMI_CPP
#define RECOVERED_COM_DAMAGE_SMALL_GLADIATOR_KIRIMOMI_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
    char pad[0x34 - 4];
    unsigned int m34;
};
class classCHARACTER {
public:
    char pad0[0x30];
    unsigned long long m30;
    char pad1[0x94 - 0x38];
    float m94;
    char pad1b[0xb2 - 0x98];
    short mB2;
    char pad2[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad3[0x244 - 0x220];
    float m244;
    float m248;
    char pad4[0x304 - 0x24c];
    short m304;
    short m306;
    char pad5[0x3b0 - 0x308];
    char m3b0[0x468 - 0x3b0];
    unsigned short m468;
    char pad6[0x46e - 0x46a];
    unsigned char m46e;
    unsigned char m46f;
    char pad7[0x4c8 - 0x470];
    signed char m4c8;
    char pad8[0x5de - 0x4c9];
    short m5de;
    char pad9[0x665 - 0x5e0];
    signed char m665;
    short m666;
    signed char m668;
};

extern "C" void Pos_set__FP14classOBJ_MODELfff(classCHARACTER *, float, float, float);
extern "C" void floor_check__21classADJ_SCR_CYLINDERFPf(void *, float *);
extern "C" int touch_check__21classADJ_SCR_CYLINDERFi(void *, int);
extern "C" void hit_stop_init__14classCHARACTERFUiUiUi(classCHARACTER *, unsigned int, unsigned int, unsigned int);
extern "C" void com_damage_change__14classCHARACTERFiii(classCHARACTER *, int, int, int);
extern "C" void Call_dmg_se__FP14classCHARACTERUiUc(classCHARACTER *, unsigned int, unsigned char);
extern "C" void frame_add_set__18classMOTION_SPLINEFiUi(classMOTION_SPLINE *, int, unsigned int);
extern "C" unsigned int seq_get__18classMOTION_SPLINEFUi(classMOTION_SPLINE *, unsigned int);

int Com_damage_small_gladiator_kirimomi(classCHARACTER *pCom)
{
    float y;

    switch (pCom->m668) {
    case 0:
        pCom->m30 |= 1;
        if (pCom->m665 == 0) {
            pCom->mB2 = (pCom->m468 + 0x980) & 0xfff;
            pCom->mpMotion->frame_add_set(396, 64);
        } else {
            pCom->mB2 = (pCom->m468 + 0x680) & 0xfff;
            pCom->mpMotion->frame_add_set(395, 64);
        }
        pCom->m244 = (5 - (pCom->m46e + 2) / 3) * (pCom->m306 / pCom->m304);
        pCom->m248 = (pCom->m46e + 2) / 3 * (-pCom->m306 / pCom->m304);
        pCom->m4c8 = 1;
        pCom->m668++;
        Call_dmg_se__FP14classCHARACTERUiUc(pCom, 0x900090d, 0);
        break;
    case 1:
        hit_stop_init__14classCHARACTERFUiUiUi(pCom, pCom->m46f, 0, 0);
        pCom->m668++;
    case 2:
        if (pCom->mpMotion->v1(0) != 0) {
            frame_add_set__18classMOTION_SPLINEFiUi(pCom->mpMotion, 0, 0);
        }
        if (pCom->m4c8 == 0) {
            Pos_set__FP14classOBJ_MODELfff(pCom, 0.0f, 0.0f, pCom->m248);
            if (!(seq_get__18classMOTION_SPLINEFUi(pCom->mpMotion, 0) & 0x200000)) {
                if (pCom->m665 == 0) {
                    pCom->mpMotion->frame_add_set(409, 64);
                } else {
                    pCom->mpMotion->frame_add_set(408, 64);
                }
            } else {
                pCom->mpMotion->frame_add_set(391, 64);
            }
            com_damage_change__14classCHARACTERFiii(pCom, 44, 3, -1);
        } else {
            if (pCom->m5de == 0) {
                Pos_set__FP14classOBJ_MODELfff(pCom, 0.0f, pCom->m244, pCom->m248);
                pCom->m244 = pCom->m244 - 1.0f;
            }
            if (touch_check__21classADJ_SCR_CYLINDERFi(pCom->m3b0, 1) & 1) {
                pCom->m30 |= 0x2000;
                if (!(seq_get__18classMOTION_SPLINEFUi(pCom->mpMotion, 0) & 0x100000)) {
                    floor_check__21classADJ_SCR_CYLINDERFPf(pCom->m3b0, &y);
                    float d = pCom->m94 - y;
                    d = d < 0.0f ? -d : d;
                    if (d < 30.0f && pCom->m244 < 0.0f) {
                        pCom->m4c8 = 0;
                        pCom->m244 = 0.0f;
                        pCom->mpMotion->frame_add_set(384, 64);
                        pCom->m668++;
                    } else {
                        pCom->mpMotion->frame_add_set(384, 64);
                    }
                    pCom->m665 = 1;
                } else {
                    pCom->mpMotion->frame_add_set(385, 64);
                    pCom->m665 = 0;
                }
                com_damage_change__14classCHARACTERFiii(pCom, 44, 2, -1);
                pCom->m248 = -pCom->m248 / 4.0f;
            }
        }
        if (pCom->m4c8 != 0) {
            pCom->mpMotion->m34 |= 8;
        }
        pCom->m30 |= 4;
        break;
    case 3:
        break;
    }
    return 0;
}

#endif
