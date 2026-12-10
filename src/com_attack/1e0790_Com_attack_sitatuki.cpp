// Recovered from com_attack.cpp: Com_attack_sitatuki at 0x1e0790, 2136 bytes.
// fable2 clean C

// Recovered from com_attack.cpp: Com_attack_sitatuki at 0x1e0790, 2136 bytes.
// Downward stab at a fallen target.  State 0 picks the bare-handed stomp or
// the weapon stab motion, states 1-2 step in and wait for the hit frame,
// state 3 plays the hit or ground-strike sounds and effects, state 4 offers
// the repeat input and states 5-6 recover.

#ifndef RECOVERED_COM_ATTACK_SITATUKI_CPP
#define RECOVERED_COM_ATTACK_SITATUKI_CPP

class classHIT;
struct VIB_WORK;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(int frame, int blend);
};

struct HIT_WORK {
    unsigned char _pad_0[120];
    unsigned long m78; // +0x78
    unsigned char _pad_80[8];
    void *m88; // +0x88
};

struct WEP_PARAM {
    unsigned char _pad_0[280];
    unsigned short m118; // +0x118
};

struct WEP_TBL {
    WEP_PARAM *mpParam;
    unsigned char _pad_4[36];
};

class classOBJ {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char mId; // +0x2
    unsigned char _pad_3[45];
    unsigned long m30; // +0x30
    unsigned char _pad_38[168];
    char *mpWmat; // +0xe0
    unsigned char _pad_e4[670];
    short m382; // +0x382
    unsigned char _pad_384[356];
    unsigned long m4e8; // +0x4e8
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char _pad_2[30];
    unsigned long mCondition; // +0x20
    unsigned char _pad_28[104];
    float mPos[4]; // +0x90
    unsigned char _pad_a0[64];
    char *mpWmat; // +0xe0
    unsigned char _pad_e4[312];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[40];
    float m248; // +0x248
    unsigned char _pad_24c[663];
    unsigned char m4e3; // +0x4e3
    unsigned char _pad_4e4[48];
    classOBJ *mpTarget; // +0x514
    unsigned char _pad_518[4];
    classOBJ *mpWeapon; // +0x51c
    unsigned char _pad_520[257];
    signed char mCom_attack_type; // +0x621
    short mCom_attack_timer; // +0x622
    signed char mCom_attack_rno0; // +0x624
    signed char mCom_attack_rno1; // +0x625
    unsigned char _pad_626[18];
    classHIT *m638; // +0x638
    unsigned char _pad_63c[1];
    unsigned char mCom_attack_work_no; // +0x63d
    unsigned char _pad_63e[132];
    unsigned char m6c2; // +0x6c2
};

extern WEP_TBL DAT_00451fe0[];
extern VIB_WORK DAT_004b1ba4 __attribute__((section(".sdata")));

extern "C" void com_attack_param_init(classCHARACTER *, int, int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void Pos_set(classCHARACTER *, float, float, float);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void se_call(unsigned int, classCHARACTER *, float *, unsigned int, signed char, unsigned char);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" HIT_WORK *get_hit_work_adr(classHIT *, int);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void Set_down_efc2(float *, int);
extern "C" void Set_foot_efc3(float *, int);
extern "C" signed char set_common_vib(VIB_WORK *, unsigned char, int, signed char);
extern "C" int Get_sndatr_id(unsigned char *, float *, float);
extern "C" int Com_attack_combo_ck(classCHARACTER *, int, unsigned int, int, int, int);
extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void com_attack_param_set(classCHARACTER *);

static inline unsigned int wep_stab_life(classOBJ *pWep)
{
    if (pWep != 0 && (pWep->m4e8 & 0x4000000)) {
        return DAT_00451fe0[pWep->mId].mpParam->m118;
    }
    return 0;
}

int Com_attack_sitatuki(classCHARACTER *pCom)
{
    classOBJ *pTgt = pCom->mpTarget;
    classOBJ *pWep = pCom->mpWeapon;
    HIT_WORK *pHit;
    int motion;
    int vib;
    unsigned long id;
    unsigned char req;
    signed char n;
    short frame;
    unsigned int limit;
    unsigned int life;
    unsigned char sndatr[16];

    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        life = wep_stab_life(pWep);
        if (pWep == 0 || life == 0
            || (pCom->mGroup == 0 && pTgt != 0 && (unsigned int)pTgt->m382 >= life
                && !(pCom->mCondition & 0x4000000) && !(pTgt->m30 & 0x200000000UL))) {
            pCom->mCom_attack_type = 0;
            com_attack_param_init(pCom, 0, 3);
            motion = 62;
            pCom->m248 = 12.0f;
        }
        else {
            pCom->mCom_attack_type = 1;
            com_attack_param_init(pCom, 1, 5);
            switch (pCom->m4e3) {
            case 1:
                switch (pWep->mId) {
                case 2:
                case 213:
                case 43:
                case 160:
                    motion = 94;
                    break;
                default:
                    motion = 92;
                    break;
                }
                break;
            case 8:
                motion = 96;
                break;
            default:
                motion = 92;
                break;
            }
            pCom->m248 = 16.0f;
        }
        com_wep_ex_motion_set(pCom, 0, 0);
        if (pCom->mCom_attack_rno1 != 0) {
            pCom->mpMotion_spline->set(motion | 0xa0500, 0x40040);
            pCom->mCom_attack_rno0 += 2;
            break;
        }
        pCom->mpMotion_spline->set(motion | 0x500, 0x40040);
        pCom->mCom_attack_rno0++;
        pCom->mCom_attack_rno1 = 1;
    case 1:
        Pos_set(pCom, 0.0f, 0.0f, pCom->m248);
        pCom->m248 -= 1.0f;
        if (pCom->m248 <= 0.0f) {
            pCom->mCom_attack_rno0++;
        }
        break;
    case 2:
        if (pCom->mCom_attack_type == 0 && frame_no_get(pCom->mpMotion_spline, 0) == 14) {
            se_call(0x0a2f0600, pCom, pCom->mPos, 0, 0, 0);
        }
        if (!(seq_get(pCom->mpMotion_spline, 0) & 0x80000000)) {
            break;
        }
        pCom->mCom_attack_rno0++;
    case 3:
        pHit = get_hit_work_adr(pCom->m638, pCom->mCom_attack_work_no);
        if (pHit->m88 != 0 && (pHit->m78 & 0x00f0000000000000UL)) {
            if (pCom->mGroup == 0) {
                if (pCom->mCom_attack_type != 0) {
                    se_call_setid_com(0x10000600, (unsigned int)pCom, pWep->mGroup, pWep->mId, pCom->mPos, 0, 0, 0);
                    se_call_setid_com(0x1b000600, (unsigned int)pCom, pWep->mGroup, pWep->mId, pCom->mPos, 0, 0, 0);
                }
                else {
                    se_call_setid_com(0x102f0600, (unsigned int)pCom, 4, 47, pCom->mPos, 0, 0, 0);
                    se_call_setid_com(0x1b2f0600, (unsigned int)pCom, 4, 47, pCom->mPos, 0, 0, 0);
                }
            }
            else {
                if (pCom->mCom_attack_type != 0) {
                    se_call_setid_com(0x2e000600, (unsigned int)pCom, pWep->mGroup, pWep->mId, pCom->mPos, 0, 0, 0);
                    se_call_setid_com(0x39000600, (unsigned int)pCom, pWep->mGroup, pWep->mId, pCom->mPos, 0, 0, 0);
                }
                else {
                    se_call_setid_com(0x2e2f0600, (unsigned int)pCom, 4, 47, pCom->mPos, 0, 0, 0);
                    se_call_setid_com(0x392f0600, (unsigned int)pCom, 4, 47, pCom->mPos, 0, 0, 0);
                }
            }
            pCom->mCom_attack_timer = frame_no_get(pCom->mpMotion_spline, 0);
            pCom->mCom_attack_rno0++;
        }
        else if (!(seq_get(pCom->mpMotion_spline, 0) & 0x80000000)) {
            if (pCom->mCom_attack_type != 0) {
                vib = 1;
                pCom->mCondition |= 0x100000000UL;
                switch (pWep->mId) {
                case 3:
                case 214:
                case 176:
                case 4:
                case 215:
                case 23:
                    Set_down_efc2((float *)(pWep->mpWmat + 240), 0);
                    vib = 3;
                    break;
                case 2:
                case 213:
                case 43:
                case 160:
                    Set_foot_efc3((float *)(pWep->mpWmat + 240), 2);
                    vib = 1;
                    break;
                case 5:
                    Set_foot_efc3((float *)(pWep->mpWmat + 752), 2);
                    vib = 1;
                    break;
                default:
                    vib = 1;
                    break;
                }
                if (pCom->mGroup == 0) {
                    set_common_vib(&DAT_004b1ba4, pCom->m6c2, 4, vib);
                    id = 0x10000600;
                }
                else {
                    id = 0x2e000600;
                }
                if (id != 0) {
                    se_call_setid_com(id, (unsigned int)pCom, pWep->mGroup, pWep->mId, pCom->mPos, 0, 0, 0);
                }
            }
            else {
                req = pCom->mGroup == 0 ? 0 : 10;
                n = Get_sndatr_id(sndatr, (float *)(pCom->mpWmat + 432), 5.0f);
                while (n >= 0) {
                    if (sndatr[n] != 255) {
                        if (sndatr[n] == 11) {
                            n--;
                            continue;
                        }
                        se_call((req << 24) | (sndatr[n] << 16) | 0x800, pCom, (float *)(pCom->mpWmat + 432), 0, 0, 0);
                    }
                    n--;
                }
            }
            pCom->mCom_attack_rno0 += 2;
        }
        break;
    case 4:
        frame = pCom->mCom_attack_timer;
        if (frame_no_get(pCom->mpMotion_spline, 0) < frame + 20
            && pCom->mCom_attack_type == 0 && pTgt != 0 && pTgt->m382 >= 0) {
            if (Com_attack_combo_ck(pCom, -1, 0x20000, -1, frame + 10, 1)) {
                pCom->mCom_attack_rno0 = 0;
            }
        }
        else {
            pCom->mCom_attack_rno0 += 2;
        }
        break;
    case 5:
        limit = pCom->mCom_attack_type ? 60 : 50;
        if (frame_no_get(pCom->mpMotion_spline, 0) >= limit) {
            pCom->mpMotion_spline->set((motion_no_get(pCom->mpMotion_spline, 0) + 1) | 0x500, 0x40040);
            pCom->mCom_attack_rno0++;
        }
        break;
    case 6:
        if (pCom->mpMotion_spline->end_check(0)) {
            return 1;
        }
        break;
    }
    com_attack_param_set(pCom);
    pCom->mCondition |= 0x204000000UL;
    return 0;
}

#endif
