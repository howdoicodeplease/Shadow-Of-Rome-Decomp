// Recovered from com_damage.cpp: Com_damage_small_gladiator_high at 0x1c1f50, 3032 bytes.
// fable2 clean C

// Recovered from com_damage.cpp: Com_damage_small_gladiator_high at 0x1c1f50, 3032 bytes.
// Small gladiator high damage: knocked back or forward, flies and bounces,
// lies down for the damage timer (the player shakes free with the pad) and
// picks the get-up, roll or counter motion.

#ifndef RECOVERED_COM_DAMAGE_SMALL_GLADIATOR_HIGH_CPP
#define RECOVERED_COM_DAMAGE_SMALL_GLADIATOR_HIGH_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(int frame, int blend);
    char pad0[0x30];
    int m34;
};
class classWEAPON {
public:
    char pad0[0x4e8];
    unsigned long m4e8;
};
class classCHARACTER {
public:
    char pad00[1];
    unsigned char mGroup;
    char pad01[0x20 - 2];
    unsigned long mCondition;
    char pad02[0x30 - 0x28];
    unsigned long long m30;
    char pad1[0x90 - 0x38];
    float mPos[4];
    char pad2[0xb2 - 0xa0];
    short mDir_y;
    char pad3[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad4[0x244 - 0x220];
    float m244;
    float m248;
    char pad5[0x304 - 0x24c];
    short m304;
    short m306;
    char pad6[0x380 - 0x308];
    short m380;
    short m382;
    char pad6b[0x3b0 - 0x384];
    char m3b0[0x460 - 0x3b0];
    unsigned long m460;
    unsigned short mDamage_dir;
    char pad7[0x46e - 0x46a];
    unsigned char m46e;
    unsigned char m46f;
    char pad8a[0x478 - 0x470];
    classCHARACTER *m478;
    char pad8[0x4c8 - 0x47c];
    signed char m4c8;
    signed char m4c9;
    char pad9a[0x4cd - 0x4ca];
    signed char mMuteki_flag;
    char pad9b[0x51c - 0x4ce];
    classWEAPON *mpWeapon;
    char pad9[0x5de - 0x520];
    short m5de;
    char pad10[0x665 - 0x5e0];
    signed char m665;
    short m666;
    signed char m668;
    char pad12[0x66c - 0x669];
    signed char m66c;
    char pad12b[0x672 - 0x66d];
    signed char m672;
    signed char m673;
    char pad14[0x6b0 - 0x674];
    float m6b0;
    char pad15[0x6bc - 0x6b4];
    short m6bc;
    char pad16[0x7ec - 0x6be];
    unsigned int m7ec;
    char pad17[0x7f4 - 0x7f0];
    unsigned int m7f4;
};

extern "C" void Call_dmg_se(classCHARACTER *, unsigned int, unsigned char);
extern "C" void hit_stop_init(classCHARACTER *, unsigned int, unsigned int, unsigned int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void com_damage_change(classCHARACTER *, int, int, int);
extern "C" void Pos_set(classCHARACTER *, float, float, float);
extern "C" int touch_check(void *, int);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" void se_call(unsigned int, classCHARACTER *, float *, unsigned int, signed char, unsigned char);
extern unsigned int DAT_004ec270;
#define RAND_STEP() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)
extern "C" int Pl_pad_input_check(classCHARACTER *);
extern "C" float Vu0_distance(float *, float *);
extern "C" int Em02_down_ud_check(classCHARACTER *);
extern "C" void null_dir_y_hosei(classMOTION_SPLINE *, short);
extern "C" void move_sub_rotate_y(classMOTION_SPLINE *, short, unsigned int);
extern "C" int Pl_guard_ck(classCHARACTER *);
extern "C" signed char guard_flag_get(classCHARACTER *);
extern "C" int damage_cancel_check(classCHARACTER *);
extern "C" void floor_check(void *, float *);

#define ABS_F(x) ((x) < 0.0f ? -(x) : (x))

int Com_damage_small_gladiator_high(classCHARACTER *pCom)
{
    float floor_y;
    int mot;
    int next = -1;
    classWEAPON *pWep = pCom->mpWeapon;

    switch (pCom->m668) {
    case 0:
        pCom->m30 |= 1;
        if (pCom->m665 == 0) {
            pCom->mpMotion->set(382, 64);
            pCom->m248 = ((pCom->m46e + 2) / 3 + 1) * (-pCom->m306 / pCom->m304);
        }
        else {
            pCom->mpMotion->set(383, 64);
            pCom->m248 = ((pCom->m46e + 2) / 3 + 1) * (pCom->m306 / pCom->m304);
        }
        Call_dmg_se(pCom, 0x0900090d, 0);
        if (pCom->m460 & 2) {
            se_call(0x01490b00, pCom, pCom->mPos, 0, 0, 0);
        }
        pCom->m244 = (4 - (pCom->m46e + 2) / 3) * (pCom->m306 / pCom->m304);
        pCom->m4c8 = 1;
        pCom->m668++;
        pCom->m30 |= 4;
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
                    pCom->mpMotion->set(390, 64);
                }
                else {
                    pCom->mpMotion->set(387, 64);
                }
            }
            else {
                if (pCom->m665 == 0) {
                    pCom->mpMotion->set(392, 64);
                }
                else {
                    pCom->mpMotion->set(391, 64);
                }
                pCom->m665 = 0;
            }
            if (pCom->m673 == 8) {
                Call_dmg_se(pCom, 0x0900090d, 0);
                se_call(0x072f0600, pCom, pCom->mPos, 0, 0, 0);
            }
            pCom->m668++;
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
                    if (ABS_F(pCom->mPos[1] - floor_y) < 30.0f && pCom->m244 < 0.0f) {
                        pCom->m4c8 = 0;
                        pCom->m244 = 0.0f;
                        if (pCom->m665 == 0) {
                            pCom->mpMotion->set(384, 64);
                        }
                        else {
                            pCom->mpMotion->set(385, 64);
                        }
                        pCom->m668++;
                    }
                    else {
                        if (pCom->m665 == 0) {
                            pCom->mpMotion->set(384, 64);
                        }
                        else {
                            pCom->mpMotion->set(385, 64);
                        }
                    }
                }
                else {
                    if (pCom->m665 == 0) {
                        pCom->mpMotion->set(384, 64);
                    }
                    else {
                        pCom->mpMotion->set(385, 64);
                    }
                }
                pCom->m665 ^= 1;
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
        pCom->m30 |= 4;
        break;
    case 3:
        if (0.0f != pCom->m248) {
            Pos_set(pCom, 0.0f, 0.0f, pCom->m248);
            if (pCom->m248 > 0.0f) {
                pCom->m248 -= 1.0f;
                if (pCom->m248 < 0.0f) {
                    pCom->m248 = 0.0f;
                }
            }
            else {
                pCom->m248 += 1.0f;
                if (pCom->m248 > 0.0f) {
                    pCom->m248 = 0.0f;
                }
            }
        }
        if (pCom->mpMotion->end_check(0)) {
            frame_add_set(pCom->mpMotion, 0, 0);
            pCom->mMuteki_flag = 0;
            pCom->m668++;
        }
        if (pCom->m4c8 != 0) {
            pCom->mpMotion->m34 |= 8;
        }
        pCom->m30 |= 8;
        break;
    case 4:
        if (pCom->m382 < 0) {
            pCom->m30 |= 0x400000008UL;
            return 1;
        }
        if (pCom->mGroup == 0) {
            pCom->m666 -= (short)(Pl_pad_input_check(pCom) * 10);
        }
        else if (pCom->m66c == 1 && pCom->m478 != 0
                 && Vu0_distance(pCom->mPos, pCom->m478->mPos) < 150.0f) {
            if (!Em02_down_ud_check(pCom)) {
                pCom->m66c = 2;
                return 1;
            }
            pCom->m666 = 0;
        }
        if (--pCom->m666 < 0) {
            pCom->m666 = 1;
            pCom->m668++;
        }
        else {
            pCom->m30 |= 0x100000000UL;
        }
        pCom->m30 |= 8;
        break;
    case 5:
        if (pCom->mGroup == 0) {
            if (pCom->m6b0 > 9.0f) {
                if (pCom->m665 == 0) {
                    next = (((pCom->mDir_y - pCom->m6bc) & 0xfff) <= 2048) + 1;
                }
                else {
                    next = (unsigned char)(((pCom->mDir_y - pCom->m6bc) & 0xfff) >= 2048) + 1;
                }
            }
            else if ((pCom->m7f4 & 0x20000) && pCom->m665 == 0
                     && (pWep == 0 || (pWep->m4e8 & 0x8000000))) {
                pCom->m66c = 2;
            }
            else if (pCom->m7ec & 0x10000) {
                next = 0;
            }
        }
        else {
            pCom->m666 = 1;
            next = 0;
            if (pCom->m665 == 2) {
                pCom->m665 = 0;
            }
            else if ((pCom->m382 > pCom->m380 / 3 && pCom->m672 != 0)
                     || (pCom->m382 > pCom->m380 / 2 && (RAND_STEP() & 0xf) == 0)) {
                if (!Em02_down_ud_check(pCom)) {
                    next = 3;
                }
                else {
                    next = (RAND_STEP() & 1) + 1;
                }
            }
        }
        switch (next) {
        case 0:
            if (Em02_down_ud_check(pCom)) {
                mot = 119;
            }
            else {
                mot = 122;
            }
            pCom->m668++;
            break;
        case 1:
            mot = 121;
            pCom->mMuteki_flag = 40;
            break;
        case 2:
            mot = 120;
            pCom->mMuteki_flag = 40;
            break;
        case 3:
            pCom->mMuteki_flag = 40;
            mot = 123;
            pCom->m668++;
            break;
        }
        if (next >= 0) {
            pCom->mpMotion->set(mot | 0xa00, 64);
            pCom->m668++;
        }
        pCom->m30 |= 8;
        break;
    case 6:
        if (pCom->mpMotion->end_check(0)) {
            null_dir_y_hosei(pCom->mpMotion, (pCom->mDir_y + 2048) & 0xfff);
            move_sub_rotate_y(pCom->mpMotion, 2048, 0);
            pCom->mpMotion->set(379, 64);
            pCom->m668++;
        }
        pCom->m30 |= 8;
        break;
    case 7:
        if (pCom->mGroup == 0) {
            if (Pl_guard_ck(pCom)) {
                pCom->m4c9 = guard_flag_get(pCom);
            }
        }
        else {
            if (damage_cancel_check(pCom)) {
                return 1;
            }
        }
        if (pCom->mpMotion->end_check(0)) {
            pCom->mCondition |= 1;
            return 1;
        }
        break;
    }
    return 0;
}

#endif
