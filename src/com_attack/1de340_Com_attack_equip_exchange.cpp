// Recovered from com_attack.cpp: Com_attack_equip_exchange at 0x1de340, 2828 bytes.
// fable2 clean C

// Recovered from com_attack.cpp: Com_attack_equip_exchange at 0x1de340, 2828 bytes.
// Swaps the held weapon for the target item: turns to it, drops what is in
// the way, reaches for the item by height (floor, waist, high), takes it and
// plays the stand-up or one-hand finish.

#ifndef RECOVERED_COM_ATTACK_EQUIP_EXCHANGE_CPP
#define RECOVERED_COM_ATTACK_EQUIP_EXCHANGE_CPP

class classCHARACTER;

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
    unsigned char _pad_3[0x90 - 3];
    float mPos[4]; // +0x90
    unsigned char _pad_a0[0x384 - 0xa0];
    classCHARACTER *mpOwner; // +0x384
    unsigned char _pad_388[0x397 - 0x388];
    signed char m397; // +0x397
    unsigned char _pad_398[0x4e8 - 0x398];
    unsigned long m4e8; // +0x4e8
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char _pad_2[30];
    unsigned long mCondition; // +0x20
    unsigned long mCondition1; // +0x28
    unsigned char _pad_30[0x90 - 0x30];
    float mPos[4]; // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y; // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x448 - 0x220];
    unsigned long m448; // +0x448
    unsigned char _pad_450[0x4ca - 0x450];
    signed char m4ca; // +0x4ca
    unsigned char _pad_4cb[0x51c - 0x4cb];
    classWEAPON *mpWeapon[4]; // +0x51c
    unsigned char _pad_52c[0x550 - 0x52c];
    classWEAPON *mpItem; // +0x550
    unsigned char _pad_554[0x621 - 0x554];
    signed char mCom_attack_type; // +0x621
    short mCom_attack_timer; // +0x622
    signed char mCom_attack_rno0; // +0x624
    signed char mCom_attack_long; // +0x625
};

extern unsigned char DAT_0055140d;

extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_move(short *, short, short);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void com_attack_equip_drop_sub(classCHARACTER *, classWEAPON *);
extern "C" void com_attack_equip_exchange_sub(classCHARACTER *, classWEAPON *);
extern "C" int Pl_crouch_ck(classCHARACTER *);
extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void se_call(unsigned int, classCHARACTER *, float *, unsigned int, signed char, unsigned char);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);

int Com_attack_equip_exchange(classCHARACTER *pChr)
{
    classCHARACTER *pCom = pChr;
    classWEAPON *pItem = pCom->mpItem;
    classWEAPON *pWep0 = pCom->mpWeapon[0];
    classWEAPON *pWep1 = pCom->mpWeapon[1];
    classWEAPON *pWep = pCom->mpWeapon[pCom->mCom_attack_type];
    int ret = 0;
    int mot;
    int mode;
    int frame;
    unsigned char crouch;
    int no;
    unsigned int fr;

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
                if (pWep0 != 0) {
                    mot = 10;
                }
                else if (pItem->mPos[1] < 60.0f + pCom->mPos[1]) {
                    mot = 10;
                }
                else if (pItem->mPos[1] < 140.0f + pCom->mPos[1]) {
                    mot = 24;
                }
                else {
                    mot = 28;
                }
                break;
            case 1:
                if (pWep1 != 0) {
                    mot = 14;
                }
                else if (pItem->mPos[1] < 60.0f + pCom->mPos[1]) {
                    mot = 14;
                }
                else if (pItem->mPos[1] < 140.0f + pCom->mPos[1]) {
                    mot = 22;
                }
                else {
                    mot = 26;
                }
                break;
            case 10:
                mot = 176;
                break;
            default:
                return 1;
            }
        }
        if (pItem != 0 && (pItem->m4e8 & 0x100000)
            && (pWep == 0 || (pWep->m4e8 & 0x100000))) {
            pCom->mCom_attack_long = 1;
        }
        else {
            pCom->mCom_attack_long = 0;
        }
        frame = 0;
        if (mot == 194) {
            if (pCom->mCondition1 & 0x80) {
                mot = 200;
            }
            mode = 1;
        }
        else if (mot == 12) {
            if (pCom->mCondition1 & 0x80) {
                frame = 8;
            }
            mode = 0;
        }
        else if (mot == 176) {
            if (pCom->mCondition1 & 0x80) {
                frame = 20;
            }
            mode = 0;
        }
        else {
            if (pCom->mCondition1 & 0x80) {
                frame = 10;
            }
            mode = 0;
        }
        if (mode == 0) {
            pCom->mpMotion_spline->set(mot | 0x500 | (frame << 16), 64);
        }
        else {
            pCom->mpMotion_spline->set(mot | 0x500 | ((4095 - frame) << 16), 192);
        }
        pCom->mCom_attack_timer = 0;
        pCom->mCom_attack_rno0++;
    case 1:
        pCom->mCom_attack_timer++;
        if (pWep == 0 && pCom->mGroup == 0 && !(DAT_0055140d & 3)) {
            if (Dir_move(&pCom->mDir_y,
                         Dir_get(pCom->mPos[0], pCom->mPos[2], pItem->mPos[0], pItem->mPos[2]),
                         288)) {
                if (pCom->mpMotion_spline->end_check(0)) {
                    frame_add_set(pCom->mpMotion_spline, 0, 0);
                }
                break;
            }
        }
        if (pCom->mCom_attack_long != 0) {
            if (pCom->mCom_attack_timer > 5) {
                frame_add_set(pCom->mpMotion_spline, 0, 0);
                pCom->mCom_attack_timer = 0;
                pCom->mCom_attack_rno0++;
            }
        }
        else {
            pCom->mCom_attack_rno0++;
        }
    case 2:
        if (pCom->mpMotion_spline->end_check(0)) {
            frame_add_set(pCom->mpMotion_spline, 0, 0);
            pCom->mCom_attack_timer = 0;
        }
        if (pCom->mCom_attack_timer == 0) {
            if ((pItem->m4e8 & 0x3ff) != 3) {
                com_attack_equip_drop_sub(pCom, pWep);
            }
            else {
                if (pWep0 != 0) {
                    com_attack_equip_drop_sub(pCom, pWep0);
                }
                if (pWep1 != 0) {
                    com_attack_equip_drop_sub(pCom, pWep1);
                }
            }
            if (!(pCom->m448 & 0xc0) || pWep == 0 || pCom->mCom_attack_type == 10
                || pItem->mPos[1] < 60.0f + pCom->mPos[1]) {
                pCom->mCom_attack_rno0 += 4;
            }
            else {
                pCom->mCom_attack_rno0++;
            }
        }
        break;
    case 3:
        pCom->mpMotion_spline->set(2571, 64);
        pCom->mCom_attack_rno0++;
        break;
    case 4:
        if (pCom->mpMotion_spline->end_check(0)) {
            switch (pCom->mCom_attack_type) {
            case 0:
                if (pItem->mPos[1] < 60.0f + pCom->mPos[1]) {
                    mot = 10;
                }
                else if (pItem->mPos[1] < 140.0f + pCom->mPos[1]) {
                    mot = 24;
                }
                else {
                    mot = 28;
                }
                break;
            case 1:
                if (pItem->mPos[1] < 60.0f + pCom->mPos[1]) {
                    mot = 14;
                }
                else if (pItem->mPos[1] < 140.0f + pCom->mPos[1]) {
                    mot = 22;
                }
                else {
                    mot = 26;
                }
                break;
            }
            pCom->mpMotion_spline->set(mot | 0x500, 64);
            pCom->mCom_attack_rno0++;
        }
        break;
    case 5:
        if (!pCom->mpMotion_spline->end_check(0)) {
            break;
        }
        frame_add_set(pCom->mpMotion_spline, 0, 0);
        pCom->mCom_attack_rno0++;
    case 6:
        if (pCom->mGroup == 0 && !(DAT_0055140d & 3)) {
            if (Dir_move(&pCom->mDir_y,
                         Dir_get(pCom->mPos[0], pCom->mPos[2], pItem->mPos[0], pItem->mPos[2]),
                         288)) {
                break;
            }
        }
        if (pItem->m397 == 3 && pItem->mpOwner == pCom) {
            com_attack_equip_exchange_sub(pCom, pItem);
        }
        crouch = pCom->mGroup == 0 && Pl_crouch_ck(pCom);
        if (!(pCom->m448 & 0xc0)) {
            switch (pCom->mCom_attack_type) {
            case 0:
            case 1:
                if (!(pItem->m4e8 & 0x40000000)) {
                    if ((pItem->m4e8 & 0x3ff) != 3) {
                        mot = 11;
                        mode = 0;
                    }
                    else {
                        mot = 13;
                        mode = 1;
                    }
                }
                else {
                    if (crouch) {
                        mot = 200;
                    }
                    else {
                        mot = 194;
                    }
                    mode = 1;
                }
                break;
            case 10:
                if (pWep0 != 0 && (pWep0->m4e8 & 0x3ff) == 3) {
                    mot = 13;
                }
                else {
                    mot = 11;
                }
                mode = 0;
                break;
            }
        }
        else {
            no = motion_no_get(pCom->mpMotion_spline, 0);
            switch (pCom->mCom_attack_type) {
            case 0:
                if (no == 10) {
                    mot = 11;
                }
                else if (no == 24) {
                    mot = 25;
                }
                else {
                    mot = 29;
                }
                mode = 0;
                break;
            case 1:
                if (no == 14) {
                    mot = 15;
                }
                else if (no == 22) {
                    mot = 23;
                }
                else {
                    mot = 27;
                }
                mode = 0;
                break;
            default:
                mot = 176;
                mode = 2;
                break;
            }
        }
        com_wep_ex_motion_set(pCom, 5, pItem->mId);
        switch (mode) {
        case 0:
            pCom->mpMotion_spline->set(mot | 0xa00, 64);
            break;
        case 1:
            if (pCom->mCom_attack_long != 0 && !crouch) {
                pCom->mpMotion_spline->set(mot | 0x80000, 64);
            }
            else {
                pCom->mpMotion_spline->set(mot, 64);
            }
            break;
        case 2:
            pCom->mpMotion_spline->set(mot | 0x0fff0a00, 192);
            break;
        }
        if (crouch) {
            pCom->mCom_attack_rno0 += 2;
        }
        else {
            pCom->mCom_attack_timer = 0;
            pCom->mCom_attack_rno0++;
        }
        break;
    case 7:
        pCom->mCom_attack_timer++;
        if (pCom->m4ca != 0 && pCom->mCom_attack_timer == 18) {
            se_call(0x1900050a, pCom, pCom->mPos, 0, 0, 0);
        }
        if (pCom->mpMotion_spline->end_check(0)) {
            ret = 1;
        }
        break;
    case 8:
        no = motion_no_get(pCom->mpMotion_spline, 0);
        fr = frame_no_get(pCom->mpMotion_spline, 0);
        if (no == 200) {
            if (pCom->mpMotion_spline->end_check(0)) {
                pCom->mCondition |= 0x80;
                ret = 1;
            }
        }
        else if (no == 13) {
            if (fr > 5) {
                pCom->mCondition |= 0x80;
                ret = 1;
            }
        }
        else if (fr > 7) {
            pCom->mCondition |= 0x80;
            ret = 1;
        }
        break;
    }
    pCom->mCondition |= 0x0002000000000000UL;
    return ret;
}

#endif
