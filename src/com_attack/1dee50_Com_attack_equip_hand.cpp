// Recovered from com_attack.cpp: Com_attack_equip_hand at 0x1dee50, 1056 bytes.
// fable2 clean C

// Recovered from com_attack.cpp: Com_attack_equip_hand at 0x1dee50, 1056 bytes.
// Takes a carried weapon in hand: plays the draw motion for the equip type
// (table at .data 0x438190), hands the weapon(s) over at the table frame and
// finishes with the stand motion.

#ifndef RECOVERED_COM_ATTACK_EQUIP_HAND_CPP
#define RECOVERED_COM_ATTACK_EQUIP_HAND_CPP

class classITEM_DISP;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(int frame, int blend);
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId; // +0x2
    unsigned char _pad_3[914];
    signed char m395; // +0x395
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char _pad_2[30];
    unsigned long mCondition; // +0x20
    unsigned long mCondition1; // +0x28
    unsigned char _pad_30[492];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[684];
    signed char m4cc; // +0x4cc
    unsigned char _pad_4cd[79];
    classWEAPON *mpWeapon[4]; // +0x51c
    unsigned char _pad_52c[170];
    signed char m5d6; // +0x5d6
    unsigned char _pad_5d7[74];
    signed char mCom_attack_type; // +0x621
    unsigned char _pad_622[2];
    signed char mCom_attack_rno0; // +0x624
    signed char mCom_attack_crouch; // +0x625
};

struct EQUIP_HAND_TBL {
    unsigned short mMot[2];
    unsigned short mFrame;
    unsigned short mWep_mot;
};

extern EQUIP_HAND_TBL DAT_00438190[];
extern classITEM_DISP DAT_004ff610;

extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void motion_id_set(classWEAPON *, int);
extern "C" void com_wep_motion_set(classCHARACTER *);
extern "C" void get_item(classITEM_DISP *, unsigned int, classWEAPON *);

static inline void equip_hand_r(classCHARACTER *pCom)
{
    classWEAPON *pWep = pCom->mpWeapon[2];
    if (pWep != 0) {
        motion_id_set(pWep, pWep->mId);
        com_wep_motion_set(pCom);
        pWep->m395 = 0;
        get_item(&DAT_004ff610, pWep->mId | 0x20000000, pWep);
    }
}

static inline void equip_hand_l(classCHARACTER *pCom)
{
    classWEAPON *pWep = pCom->mpWeapon[3];
    if (pWep != 0) {
        motion_id_set(pWep, pWep->mId);
        com_wep_motion_set(pCom);
        pWep->m395 = 1;
        get_item(&DAT_004ff610, pWep->mId | 0x20110000, pWep);
    }
}

int Com_attack_equip_hand(classCHARACTER *pCom)
{
    int ret = 0;
    int blend;
    signed char type;

    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCom_attack_crouch = (pCom->mCondition1 & 0x80) != 0;
        blend = pCom->mGroup == 0 ? 64 : 0;
        if (pCom->mCom_attack_type == 4) {
            com_wep_ex_motion_set(pCom, 1, 0);
            if (pCom->mpWeapon[2] != 0 || pCom->m4cc > 1) {
                pCom->mpMotion_spline->set(2793, blend);
                pCom->mCom_attack_rno0 += 2;
            }
            else {
                pCom->mpMotion_spline->set(2796, blend);
                pCom->mCom_attack_rno0 += 3;
            }
        }
        else {
            com_wep_ex_motion_set(pCom, DAT_00438190[pCom->mCom_attack_type].mWep_mot, 0);
            pCom->mpMotion_spline->set(
                DAT_00438190[pCom->mCom_attack_type].mMot[pCom->mCom_attack_crouch] | 0x0fff0a00,
                blend | 0x80);
            pCom->mCom_attack_rno0++;
        }
        break;
    case 1:
        type = pCom->mCom_attack_type;
        if (frame_no_get(pCom->mpMotion_spline, 0) <= DAT_00438190[type].mFrame) {
            switch (type) {
            case 0:
            case 3:
                equip_hand_r(pCom);
                break;
            case 1:
                equip_hand_l(pCom);
                break;
            case 2:
                equip_hand_r(pCom);
                equip_hand_l(pCom);
                break;
            }
            pCom->mCom_attack_rno0 += 2;
        }
        break;
    case 2:
        if (pCom->mpMotion_spline->end_check(0)) {
            equip_hand_r(pCom);
            if (pCom->m4cc > 1) {
                pCom->m4cc = 1;
                pCom->m5d6++;
            }
            blend = pCom->mGroup == 0 ? 64 : 0;
            com_wep_ex_motion_set(pCom, 1, 0);
            pCom->mpMotion_spline->set(237, blend);
            pCom->mCom_attack_rno0++;
        }
        break;
    case 3:
        if (pCom->mpMotion_spline->end_check(0)) {
            ret = 1;
        }
        break;
    }
    if (pCom->mCom_attack_crouch != 0) {
        pCom->mCondition |= 0x80;
    }
    pCom->mCondition |= 0x0002000000000000UL;
    return ret;
}

#endif
