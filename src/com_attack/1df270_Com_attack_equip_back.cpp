// Recovered from com_attack.cpp: Com_attack_equip_back at 0x1df270, 760 bytes.
// small clean C

// Com_attack_equip_back  0x1df270  (760 bytes)
// Puts the weapon(s) in hand back: plays the sheathe motion for the equip
// type (table at .data 0x438170: crouch/stand motion, hand-over frame),
// stores the weapon(s) at that frame and waits for the motion to end.
// Step 3 just takes an arrow back and finishes.

#ifndef RECOVERED_COM_ATTACK_EQUIP_BACK_CPP
#define RECOVERED_COM_ATTACK_EQUIP_BACK_CPP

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

extern unsigned short DAT_00438170[5][3];
extern classITEM_DISP DAT_004ff610;

extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void motion_id_set(classWEAPON *, int);
extern "C" void com_wep_motion_set(classCHARACTER *);
extern "C" void get_item(classITEM_DISP *, unsigned int, classWEAPON *);

static inline void equip_back_r(classCHARACTER *pCom)
{
    classWEAPON *pWep = pCom->mpWeapon[0];
    if (pWep != 0) {
        motion_id_set(pWep, -1);
        pWep->m395 = 2;
        get_item(&DAT_004ff610, pWep->mId | 0x20200000, pWep);
    }
}

static inline void equip_back_l(classCHARACTER *pCom)
{
    classWEAPON *pWep = pCom->mpWeapon[1];
    if (pWep != 0) {
        motion_id_set(pWep, -1);
        pWep->m395 = 3;
        get_item(&DAT_004ff610, pWep->mId | 0x20310000, pWep);
    }
}

int Com_attack_equip_back(classCHARACTER *pCom)
{
    int ret_flag = 0;
    signed char type;

    switch (pCom->mCom_attack_rno0) {
    case 0:
        com_wep_ex_motion_set(pCom, 1, 0);
        pCom->mCom_attack_crouch = (pCom->mCondition1 & 0x80) != 0;
        pCom->mpMotion_spline->set(
            DAT_00438170[pCom->mCom_attack_type][pCom->mCom_attack_crouch] | 0x0a00,
            pCom->mGroup == 0 ? 64 : 0);
        pCom->mCom_attack_rno0++;
    case 1:
        type = pCom->mCom_attack_type;
        if (frame_no_get(pCom->mpMotion_spline, 0) >= DAT_00438170[type][2]) {
            switch (type) {
            case 0:
            case 3:
            case 4:
                equip_back_r(pCom);
                if (pCom->mCom_attack_type == 4)
                    pCom->mCom_attack_rno0 += 2;
                else
                    pCom->mCom_attack_rno0++;
                break;
            case 1:
                equip_back_l(pCom);
                pCom->mCom_attack_rno0++;
                break;
            case 2:
                equip_back_r(pCom);
                equip_back_l(pCom);
                pCom->mCom_attack_rno0++;
                break;
            }
            com_wep_motion_set(pCom);
        }
        break;
    case 2:
        if (pCom->mpMotion_spline->end_check(0))
            ret_flag = 1;
        break;
    case 3:
        pCom->m4cc = 2;
        ret_flag = 1;
        pCom->m5d6--;
        break;
    }
    if (pCom->mCom_attack_crouch != 0)
        pCom->mCondition |= 0x80;
    pCom->mCondition |= 0x0002000000000000UL;
    return ret_flag;
}

#endif
