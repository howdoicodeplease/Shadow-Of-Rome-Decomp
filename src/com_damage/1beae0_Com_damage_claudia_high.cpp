// Recovered from com_damage.cpp: Com_damage_claudia_high at 0x1beae0, 2288 bytes.
// fable2 clean C

// Recovered from com_damage.cpp: Com_damage_claudia_high at 0x1beae0, 2288 bytes.
// Claudia's high damage: knocked back or forward, flies and bounces like
// the launch damages, slides to a stop and gets up by motion and frame.

#ifndef RECOVERED_COM_DAMAGE_CLAUDIA_HIGH_CPP
#define RECOVERED_COM_DAMAGE_CLAUDIA_HIGH_CPP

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
    char pad6[0x382 - 0x308];
    short m382;
    char pad6b[0x3b0 - 0x384];
    char m3b0[0x460 - 0x3b0];
    unsigned long m460;
    unsigned short mDamage_dir;
    char pad7[0x46e - 0x46a];
    unsigned char m46e;
    unsigned char m46f;
    char pad8[0x4c8 - 0x470];
    signed char m4c8;
    char pad9a[0x4cd - 0x4c9];
    signed char mMuteki_flag;
    char pad9[0x5de - 0x4ce];
    short m5de;
    char pad10[0x665 - 0x5e0];
    signed char m665;
    char pad11[0x668 - 0x666];
    signed char m668;
    char pad12[0x670 - 0x669];
    signed char m670;
    char pad13[0x673 - 0x671];
    signed char m673;
    char pad14[0x7c7 - 0x674];
    signed char m7c7;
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
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" int damage_cancel_check(classCHARACTER *);
extern "C" void floor_check(void *, float *);

#define ABS_F(x) ((x) < 0.0f ? -(x) : (x))

int Com_damage_claudia_high(classCHARACTER *pCom)
{
    float floor_y;
    int frame;
    int next;
    int no;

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
                    pCom->mpMotion->set(387, 64);
                }
                else {
                    pCom->mpMotion->set(390, 64);
                }
            }
            else {
                if (pCom->m665 == 0) {
                    pCom->mpMotion->set(391, 64);
                }
                else {
                    pCom->mpMotion->set(392, 64);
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
                            pCom->mpMotion->set(398, 64);
                        }
                        else {
                            pCom->mpMotion->set(399, 64);
                        }
                    }
                }
                else {
                    if (pCom->m665 == 0) {
                        pCom->mpMotion->set(400, 64);
                    }
                    else {
                        pCom->mpMotion->set(401, 64);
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
        next = 0;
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
        frame = frame_no_get(pCom->mpMotion, 0);
        no = motion_no_get(pCom->mpMotion, 0);
        if (pCom->m382 < 0) {
            no = -1;
        }
        switch (no) {
        case 131:
            if (frame > 15) {
                next = 1;
            }
            break;
        case 135:
            if (frame > 22) {
                next = 1;
            }
            break;
        case 128:
            if (frame > 30) {
                next = 1;
            }
            break;
        case 129:
            if (frame > 24) {
                next = 2;
            }
            break;
        case 134:
            if (frame > 34) {
                next = 2;
            }
            break;
        case 136:
            if (frame > 38) {
                next = 2;
            }
            break;
        default:
            if (pCom->mpMotion->end_check(0)) {
                frame_add_set(pCom->mpMotion, 0, 0);
                pCom->mMuteki_flag = 0;
                com_damage_change(pCom, 52, 4, -1);
                return 0;
            }
            break;
        }
        switch (next) {
        case 1:
            pCom->mpMotion->set(0x1e0f77, 64);
            pCom->m668 = 4;
            break;
        case 2:
            pCom->mpMotion->set(2683, 64);
            pCom->m668 = 4;
            break;
        }
        if (pCom->mGroup == 2 && pCom->m670 == 0) {
            pCom->m7c7 = 1;
        }
        if (pCom->m4c8 != 0) {
            pCom->mpMotion->m34 |= 8;
        }
        break;
    case 4:
        if (pCom->mGroup == 2 && pCom->m670 == 0) {
            pCom->m7c7 = 1;
        }
        if (pCom->mGroup == 2 && damage_cancel_check(pCom)) {
            return 1;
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
