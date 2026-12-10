// Recovered from com_damage.cpp: Com_damage_guard at 0x1c8c80, 1004 bytes.
// se_call_setid_com real prototype (unsigned char args) fixes the arg scheduling; .sdata extern for se_counter

#ifndef RECOVERED_COM_DAMAGE_GUARD_CPP
#define RECOVERED_COM_DAMAGE_GUARD_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classWEAPON {
public:
    char pad0[0x4e8];
    unsigned long long m4e8;
};
class classCHARACTER {
public:
    unsigned char m0;
    unsigned char mGroup;
    unsigned char mId;
    char pad0[0x20 - 3];
    unsigned long long m20;
    char pad1[0x30 - 0x28];
    unsigned long long m30;
    char pad2[0x90 - 0x38];
    float mPos[4];
    char pad3[0xb2 - 0xa0];
    short mDir_y;
    char pad4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad5[0x448 - 0x220];
    unsigned long long m448;
    char pad5b[0x484 - 0x450];
    classCHARACTER *pHold;
    char pad5c[0x4fe - 0x488];
    short m4fe;
    float m500;
    char pad6[0x51c - 0x504];
    classWEAPON *pWep_rh;
    classWEAPON *pWep_lh;
    char pad6b[0x665 - 0x524];
    signed char m665;
    char pad7[0x668 - 0x666];
    signed char m668;
};
extern unsigned char DAT_004b1c14 __attribute__((section(".sdata")));
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void Com_damage_guard_efc_set(classCHARACTER *, int);
extern "C" void se_call_setid_com(unsigned int, classCHARACTER *, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void Pos_set2(float *, int, float, float, float);
extern "C" int Dir_move(short *pDir, short tgt_dir, short add_dir);
extern "C" int damage_cancel_check(classCHARACTER *);

int Com_damage_guard(classCHARACTER *pCom)
{
    classCHARACTER *pHold_char = pCom->pHold;
    classWEAPON *pWep_rh = pCom->pWep_rh;
    classWEAPON *pWep_lh = pCom->pWep_lh;
    int ret_flag = 0;
    int guard_dir_flag = pCom->m665 >> 4;
    int guard_slide_flag = pCom->m665 & 0xf;
    int motion;
    switch (pCom->m668) {
    case 0:
        pCom->m30 |= 1;
        DAT_004b1c14 = 2;
        switch (guard_dir_flag) {
        case 1:
            com_wep_ex_motion_set(pCom, 0, 0);
            if (pWep_rh) {
                if ((pWep_rh->m4e8 & 3) != 3) {
                    if (guard_slide_flag) motion = 65; else motion = 223;
                } else {
                    if (guard_slide_flag) motion = 65; else motion = 221;
                }
            } else {
                if (guard_slide_flag) motion = 65; else motion = 221;
            }
            break;
        case 2:
            com_wep_ex_motion_set(pCom, 1, 0);
            if (pWep_lh)
                if (guard_slide_flag) motion = 254; else motion = 253;
            else
                if (guard_slide_flag) motion = 65; else motion = 221;
            break;
        case 3:
            if ((pHold_char->m448 & 7) == 2) {
                guard_slide_flag = 0;
                pCom->m665 &= 0xf0;
            }
            if (guard_slide_flag)
                if (!(pHold_char->m448 & 7)) motion = 105; else motion = 86;
            else
                motion = 84;
            break;
        }
        Com_damage_guard_efc_set(pCom, guard_dir_flag);
        pCom->mpMotion->frame_add_set(motion | 0x100, 64);
        if (guard_slide_flag) {
            if (pWep_lh && guard_dir_flag == 2)
                pCom->m500 = -15.0f;
            else
                pCom->m500 = -20.0f;
            if (pCom->mGroup == 2)
                pCom->m500 = 2.0f * pCom->m500 / 3.0f;
        } else {
            pCom->m500 = -10.0f;
        }
        pCom->m668++;
    case 1:
        if (--DAT_004b1c14 == 0) {
            if (pCom->mGroup == 0)
                se_call_setid_com(0x2100050a, pCom, pCom->mGroup, pCom->mId, pCom->mPos, 0, 0, 0);
            else
                se_call_setid_com(0x2100090a, pCom, pCom->mGroup, pCom->mId, pCom->mPos, 0, 0, 0);
            pCom->m668++;
        }
    case 2:
        if (pCom->m500 != 0.0f) {
            Pos_set2(pCom->mPos, pCom->m4fe, 0.0f, 0.0f, pCom->m500);
            pCom->m500 = pCom->m500 + 0.75f;
            if (pCom->m500 > 0.0f)
                pCom->m500 = 0.0f;
        }
        Dir_move(&pCom->mDir_y, pCom->m4fe, 256);
        if (pCom->mGroup == 2 && damage_cancel_check(pCom) != 0)
            ret_flag = 1;
        if (pCom->mpMotion->end_check(0) != 0)
            ret_flag = 1;
        break;
    }
    if (guard_dir_flag != 3)
        pCom->m20 |= 0x20000002ULL;
    else
        pCom->m20 |= 0x20200002ULL;
    return ret_flag;
}

#endif
