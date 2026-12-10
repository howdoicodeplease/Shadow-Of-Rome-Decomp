// Recovered from com_attack.cpp: Com_attack_equip_drop at 0x1dddb0, 1064 bytes.
// fable2 clean C

// Recovered from com_attack.cpp: Com_attack_equip_drop at 0x1dddb0, 1064 bytes.
// Drops the weapon of the given equip slot: picks the drop motion from the
// slot, stance and weapon state, lets go of the weapon when the motion ends
// (or early when the weapon is flagged) and returns to the stand motion.

#ifndef RECOVERED_COM_ATTACK_EQUIP_DROP_CPP
#define RECOVERED_COM_ATTACK_EQUIP_DROP_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(int frame, int blend);
};

class classWEAPON {
public:
    unsigned char _pad_0[1256];
    unsigned long m4e8; // +0x4e8
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char _pad_2[30];
    unsigned long mCondition; // +0x20
    unsigned long mCondition1; // +0x28
    unsigned char _pad_30[96];
    float mPos[4]; // +0x90
    unsigned char _pad_a0[380];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[552];
    unsigned long m448; // +0x448
    unsigned char _pad_450[122];
    signed char m4ca; // +0x4ca
    unsigned char _pad_4cb[81];
    classWEAPON *mpWeapon[4]; // +0x51c
    unsigned char _pad_52c[245];
    signed char mCom_attack_type; // +0x621
    short mCom_attack_timer; // +0x622
    signed char mCom_attack_rno0; // +0x624
};

extern "C" void se_call(unsigned int, classCHARACTER *, float *, unsigned int, signed char, unsigned char);
extern "C" void com_attack_equip_drop_sub(classCHARACTER *, classWEAPON *);
extern "C" int Pl_crouch_ck(classCHARACTER *);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);

int Com_attack_equip_drop(classCHARACTER *pCom)
{
    classWEAPON *pWep0 = pCom->mpWeapon[0];
    classWEAPON *pWep = pCom->mpWeapon[pCom->mCom_attack_type];
    int ret = 0;
    int mot;
    int ofs;
    int rev;

    switch (pCom->mCom_attack_rno0) {
    case 0:
        if (!(pCom->m448 & 0xc0)) {
            switch (pCom->mCom_attack_type) {
            case 0:
            case 10:
                if (pCom->m4ca != 0) {
                    mot = 194;
                }
                else if (pWep0 != 0 && (pWep0->m4e8 & 3) == 3) {
                    mot = 12;
                }
                else {
                    mot = 10;
                }
                break;
            case 1:
                mot = 10;
                break;
            default:
                return 1;
            }
        }
        else {
            switch (pCom->mCom_attack_type) {
            case 0:
                mot = 10;
                break;
            case 1:
                mot = 14;
                break;
            case 10:
                mot = 176;
                break;
            default:
                return 1;
            }
        }
        ofs = 0;
        if (mot == 194) {
            if (pCom->mCondition1 & 0x80) {
                mot = 200;
            }
            rev = 1;
        }
        else if (mot == 12) {
            if (pCom->mCondition1 & 0x80) {
                ofs = 8;
            }
            rev = 0;
        }
        else {
            if (pCom->mCondition1 & 0x80) {
                ofs = 10;
            }
            rev = 0;
        }
        if (!rev) {
            pCom->mpMotion_spline->set(mot | 0x500 | (ofs << 16), 64);
        }
        else {
            pCom->mpMotion_spline->set(mot | 0x500 | ((4095 - ofs) << 16), 192);
        }
        pCom->mCom_attack_timer = 0;
        pCom->mCom_attack_rno0++;
        break;
    case 1:
        pCom->mCom_attack_timer++;
        if (pCom->m4ca != 0 && pCom->mCom_attack_timer == 14) {
            se_call(0x1a00050a, pCom, pCom->mPos, 0, 0, 0);
        }
        if (pCom->mpMotion_spline->end_check(0)) {
            com_attack_equip_drop_sub(pCom, pWep);
            if (!(pCom->m448 & 0xc0) || pCom->mCom_attack_type != 10) {
                if (!(pCom->m448 & 0xc0)) {
                    mot = 11;
                }
                else if (pCom->mCom_attack_type == 0) {
                    mot = 11;
                }
                else {
                    mot = 15;
                }
                pCom->mpMotion_spline->set(mot | 0xa00, 64);
            }
            else {
                pCom->mpMotion_spline->set(0x0fff0ab0, 192);
            }
            if (pCom->mGroup == 0 && Pl_crouch_ck(pCom)) {
                pCom->mCom_attack_rno0 += 2;
            }
            else {
                pCom->mCom_attack_rno0++;
            }
        }
        else if ((pWep->m4e8 & 0x100000) && pCom->mCom_attack_timer > 10) {
            com_attack_equip_drop_sub(pCom, pWep);
            pCom->mpMotion_spline->set(((4095 - frame_no_get(pCom->mpMotion_spline, 0)) << 16) | 0xa0b, 64);
            pCom->mCom_attack_rno0++;
        }
        break;
    case 2:
        if (pCom->mpMotion_spline->end_check(0)) {
            ret = 1;
        }
        break;
    case 3:
        pCom->mCondition |= 0x80;
        ret = 1;
        break;
    }
    pCom->mCondition |= 0x0002000000000000UL;
    return ret;
}

#endif
