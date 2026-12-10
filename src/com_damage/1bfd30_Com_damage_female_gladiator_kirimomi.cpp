// Recovered from com_damage.cpp: Com_damage_female_gladiator_kirimomi at 0x1bfd30, 1224 bytes.
// fable2 clean C

// Recovered from com_damage.cpp: Com_damage_female_gladiator_kirimomi at 0x1bfd30, 1224 bytes.
// Spinning launch (kirimomi) damage: sets the launch speeds from the cut result,
// flies until the floor is touched and then lands or bounces.

#ifndef RECOVERED_COM_DAMAGE_FEMALE_GLADIATOR_KIRIMOMI_CPP
#define RECOVERED_COM_DAMAGE_FEMALE_GLADIATOR_KIRIMOMI_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(int frame, int blend);
    char pad0[0x30];
    int m34;
};
class classCHARACTER {
public:
    char pad0[0x30];
    unsigned long long m30;
    char pad1[0x94 - 0x38];
    float mPos_y;
    char pad2[0xb2 - 0x98];
    short mDir_y;
    char pad3[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad4[0x244 - 0x220];
    float m244;
    float m248;
    char pad5[0x304 - 0x24c];
    short m304;
    short m306;
    char pad6[0x3b0 - 0x308];
    char m3b0[0x468 - 0x3b0];
    unsigned short mDamage_dir;
    char pad7[0x46e - 0x46a];
    unsigned char m46e;
    unsigned char m46f;
    char pad8[0x4c8 - 0x470];
    signed char m4c8;
    char pad9[0x5de - 0x4c9];
    short m5de;
    char pad10[0x665 - 0x5e0];
    signed char m665;
    char pad11[0x668 - 0x666];
    signed char m668;
};

extern "C" void Call_dmg_se(classCHARACTER *, unsigned int, unsigned char);
extern "C" void hit_stop_init(classCHARACTER *, unsigned int, unsigned int, unsigned int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void com_damage_change(classCHARACTER *, int, int, int);
extern "C" void Pos_set(classCHARACTER *, float, float, float);
extern "C" int touch_check(void *, int);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" void floor_check(void *, float *);

#define ABS_F(x) ((x) < 0.0f ? -(x) : (x))

int Com_damage_female_gladiator_kirimomi(classCHARACTER *pCom)
{
    float floor_y;

    switch (pCom->m668) {
    case 0:
        pCom->m30 |= 1;
        if (pCom->m665 == 0) {
            pCom->mDir_y = (pCom->mDamage_dir + 2432) & 0xfff;
            pCom->mpMotion->set(396, 64);
        }
        else {
            pCom->mDir_y = (pCom->mDamage_dir + 1664) & 0xfff;
            pCom->mpMotion->set(395, 64);
        }
        Call_dmg_se(pCom, 0x0900090d, 0);
        pCom->m244 = (5 - (pCom->m46e + 2) / 3) * (pCom->m306 / pCom->m304);
        pCom->m248 = ((pCom->m46e + 2) / 3) * (-pCom->m306 / pCom->m304);
        pCom->m4c8 = 1;
        pCom->m668++;
        break;
    case 1:
        hit_stop_init(pCom, pCom->m46f, 0, 0);
        pCom->m668++;
    case 2:
        if (pCom->mpMotion->end_check(0)) {
            frame_add_set(pCom->mpMotion, 0, 0);
        }
        if (pCom->m4c8 == 0) {
            Pos_set(pCom, 0.0f, 0.0f, pCom->m248);
            if (!(seq_get(pCom->mpMotion, 0) & 0x200000)) {
                if (pCom->m665 == 0) {
                    pCom->mpMotion->set(0x160199, 64);
                }
                else {
                    pCom->mpMotion->set(0x160198, 64);
                }
            }
            else {
                pCom->mpMotion->set(391, 64);
            }
            pCom->m665 = 1;
            com_damage_change(pCom, 52, 3, -1);
        }
        else {
            if (pCom->m5de == 0) {
                Pos_set(pCom, 0.0f, pCom->m244, pCom->m248);
                pCom->m244 -= 1.0f;
            }
            if (touch_check(pCom->m3b0, 1) & 1) {
                pCom->m30 |= 0x2000;
                if (!(seq_get(pCom->mpMotion, 0) & 0x100000)) {
                    floor_check(pCom->m3b0, &floor_y);
                    if (ABS_F(pCom->mPos_y - floor_y) < 30.0f && pCom->m244 < 0.0f) {
                        pCom->m4c8 = 0;
                        pCom->m244 = 0.0f;
                        pCom->mpMotion->set(384, 64);
                        pCom->m668++;
                    }
                    else {
                        pCom->mpMotion->set(398, 64);
                    }
                    pCom->m665 = 1;
                }
                else {
                    pCom->mpMotion->set(401, 64);
                    pCom->m665 = 0;
                }
                com_damage_change(pCom, 52, 2, -1);
                if (pCom->m665 == 0) {
                    pCom->m248 = -ABS_F(pCom->m248) / 4.0f;
                }
                else {
                    pCom->m248 = ABS_F(pCom->m248) / 4.0f;
                }
            }
        }
        if (pCom->m4c8 != 0) {
            pCom->mpMotion->m34 |= 8;
        }
        break;
    case 3:
        break;
    }
    pCom->m30 |= 4;
    return 0;
}

#endif
