// Recovered from com_damage.cpp: Com_damage_tiger_high at 0x1be120, 1256 bytes.
// fable2 clean C

// Recovered from com_damage.cpp: Com_damage_tiger_high at 0x1be120, 1256 bytes.
// Tiger high damage: knocked back or forward by damage type, slides, lies
// down for the damage timer and turns round while getting up.

#ifndef RECOVERED_COM_DAMAGE_TIGER_HIGH_CPP
#define RECOVERED_COM_DAMAGE_TIGER_HIGH_CPP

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
    char pad6[0x382 - 0x308];
    short m382;
    char m384[0x468 - 0x384];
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
    short m666;
    signed char m668;
    signed char m669;
    signed char m66a;
    signed char m66b;
};

extern "C" void Call_dmg_se(classCHARACTER *, unsigned int, unsigned char);
extern "C" void hit_stop_init(classCHARACTER *, unsigned int, unsigned int, unsigned int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void com_damage_change(classCHARACTER *, int, int, int);
extern "C" void Pos_set(classCHARACTER *, float, float, float);
extern "C" int touch_check(void *, int);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" void set_down_efc(classCHARACTER *, int, int);
extern "C" void null_dir_y_hosei(classMOTION_SPLINE *, short);
extern "C" void move_sub_rotate_y(classMOTION_SPLINE *, short, unsigned int);
extern "C" void floor_check(void *, float *);

#define ABS_F(x) ((x) < 0.0f ? -(x) : (x))

int Com_damage_tiger_high(classCHARACTER *pCom)
{
    int ret = 0;
    short rot;

    switch (pCom->m668) {
    case 0:
        pCom->m30 |= 1;
        if (pCom->m665 == 0) {
            pCom->mpMotion->set(895, 64);
            pCom->mDir_y = (pCom->mDamage_dir + 2048) & 0xfff;
            pCom->m248 = ((pCom->m46e + 2) / 3 + 1) * (-pCom->m306 / pCom->m304);
        }
        else {
            pCom->mpMotion->set(896, 64);
            pCom->mDir_y = pCom->mDamage_dir & 0xfff;
            pCom->m248 = ((pCom->m46e + 2) / 3 + 1) * (pCom->m306 * 2 / pCom->m304);
        }
        pCom->m244 = (4 - (pCom->m46e + 2) / 3) * (pCom->m306 / pCom->m304);
        pCom->m4c8 = 1;
        pCom->m668++;
        pCom->m669 = 0;
        pCom->m66b = 0;
        Call_dmg_se(pCom, 0x0900090d, 0);
    case 1:
        if (pCom->mpMotion->end_check(0)) {
            frame_add_set(pCom->mpMotion, 0, 0);
            pCom->m669 = 1;
        }
        if (pCom->m4c8 == 0) {
            if (pCom->m66b == 0) {
                pCom->m66b++;
            }
            Pos_set(pCom, 0.0f, 0.0f, pCom->m248);
            if (pCom->m669 != 0) {
                if (pCom->m665 == 0) {
                    pCom->mpMotion->set(0x1000037f, 64);
                }
                else {
                    pCom->mpMotion->set(0x10000380, 64);
                }
                pCom->m668 = 2;
            }
        }
        else {
            Pos_set(pCom, 0.0f, pCom->m244, pCom->m248);
            pCom->m244 -= 1.0f;
            pCom->mpMotion->m34 |= 8;
        }
        if (seq_get(pCom->mpMotion, 0) & 0x200000) {
            set_down_efc(pCom, 0, 2);
        }
        pCom->m30 |= 4;
        break;
    case 2:
        if (pCom->mpMotion->end_check(0)) {
            frame_add_set(pCom->mpMotion, 0, 0);
            pCom->m668 = 3;
        }
        if (seq_get(pCom->mpMotion, 0) & 0x200000) {
            set_down_efc(pCom, 0, 2);
        }
        pCom->m30 |= 8;
        break;
    case 3:
        if (pCom->m382 < 0) {
            pCom->m30 |= 0x400000000UL;
            return 1;
        }
        if (--pCom->m666 < 0) {
            pCom->m668 = 4;
        }
        else {
            pCom->m30 |= 0x100000000UL;
        }
        pCom->m30 |= 8;
        break;
    case 4:
        if (motion_no_get(pCom->mpMotion, 0) == 127) {
            rot = 832;
        }
        else {
            rot = -1024;
        }
        pCom->mpMotion->set(122, 0x40040);
        null_dir_y_hosei(pCom->mpMotion, (pCom->mDir_y + rot) & 0xfff);
        move_sub_rotate_y(pCom->mpMotion, rot, 0);
        pCom->m668++;
    case 5:
        if (pCom->mpMotion->end_check(0)) {
            ret = 1;
        }
        break;
    }
    return ret;
}

#endif
