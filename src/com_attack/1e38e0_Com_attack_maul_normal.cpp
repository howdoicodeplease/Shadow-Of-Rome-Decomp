// Recovered from com_attack.cpp: Com_attack_maul_normal at 0x1e38e0, 1440 bytes.
// ternary abs; 64-bit sound id; 128-bit ULL mask; inverted state-2 test

// Recovered from com_attack.cpp: Com_attack_maul_normal at 0x1e38e0, 1440 bytes.
// Maul swing.  State 0 picks the overhead smash (0xa36, state 3) when the
// target is within 180 units and less than 60 units apart in body-centre
// height, otherwise the normal swing (0xa33, state 1).  State 1 charges, and
// past frame 40 plays the impact (vibration, quake and sound for a player)
// and the maul effect 5 units below the weapon tip, going to state 2 when a
// hit was caught in time; before that it records a fresh hit's target.
// State 2 offers the follow-up combo (motion 1461, state 4) up to frame 48.
// States 3 and 4 return 1 when the motion ends, state 4 turning the character
// first.  In state 4 the 1-on-1 aux camera frames both fighters.

#ifndef RECOVERED_COM_ATTACK_MAUL_NORMAL_CPP
#define RECOVERED_COM_ATTACK_MAUL_NORMAL_CPP

#include "include/vu0.h"

class classCAMERA_CTRL;
class classSCREEN_EFFECT;
class classHIT;
struct VIB_WORK;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};

struct HIT_WORK {
    unsigned char _pad_0[120];
    unsigned long long m78; // +0x78
    unsigned char _pad_80[8];
    void *m88; // +0x88
};

class classOBJ {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char mId; // +0x2
    unsigned char _pad_3[45];
    unsigned long m30; // +0x30
    unsigned char _pad_38[88];
    float mPos[4] __attribute__((aligned(16))); // +0x90
    unsigned char _pad_a0[64];
    char *me0; // +0xe0
    unsigned char _pad_e4[540];
    float m300; // +0x300
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char _pad_2[30];
    unsigned long mCondition; // +0x20
    unsigned long m28; // +0x28
    unsigned char _pad_30[96];
    float mPos[4] __attribute__((aligned(16))); // +0x90
    unsigned char _pad_a0[18];
    short mb2; // +0xb2
    unsigned char _pad_b4[360];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[224];
    float m300; // +0x300
    unsigned char _pad_304[528];
    classOBJ *mpTarget; // +0x514
    unsigned char _pad_518[4];
    classOBJ *mpWeapon; // +0x51c
    unsigned char _pad_520[257];
    signed char mCom_attack_type; // +0x621
    unsigned char _pad_622[2];
    signed char mCom_attack_rno0; // +0x624
    unsigned char _pad_625[11];
    unsigned int mCom_attack_ctrl_trg_c; // +0x630
    unsigned char _pad_634[4];
    classHIT *m638; // +0x638
    unsigned char _pad_63c[1];
    unsigned char mCom_attack_work_no; // +0x63d
    unsigned char _pad_63e[14];
    signed char mCom_attack_combo_count; // +0x64c
    unsigned char _pad_64d[7];
    short mCom_attack_tame_timer; // +0x654
    unsigned char _pad_656[108];
    unsigned char m6c2; // +0x6c2
    unsigned char _pad_6c3[21];
    classOBJ *m6d8; // +0x6d8
};

extern char DAT_004e6980[];
extern char DAT_00523230[];
extern VIB_WORK DAT_004b1ba4 __attribute__((section(".sdata")));

extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void com_attack_param_init(classCHARACTER *, int, int);
extern "C" void Com_attack_tame_ck(classCHARACTER *, int, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" signed char set_common_vib(VIB_WORK *, unsigned char, int, int);
extern "C" void quake_on(classSCREEN_EFFECT *, unsigned char, unsigned short, unsigned short, unsigned short);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" unsigned int Set_maul_efc(float *);
extern "C" HIT_WORK *get_hit_work_adr(classHIT *, int);
extern "C" int Com_attack_combo_ck(classCHARACTER *, int, unsigned int, int, int, int);
extern "C" void null_dir_y_hosei(classMOTION_SPLINE *, short);
extern "C" void move_sub_rotate_y(classMOTION_SPLINE *, short, unsigned int);
extern "C" void com_attack_param_set(classCHARACTER *);
extern "C" int set_1on1_aux_camera(classCAMERA_CTRL *, float *, float *, float, float, short, short, unsigned char);
extern "C" float sqrtf(float);

int Com_attack_maul_normal(classCHARACTER *pCom)
{
    classOBJ *pWep = pCom->mpWeapon;
    classOBJ *pTgt;

    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        if (pCom->mGroup == 0)
            pTgt = pCom->m6d8;
        else
            pTgt = pCom->mpTarget;
        com_wep_ex_motion_set(pCom, 0, 0);
        if (pTgt != 0 && !(pTgt->m30 & (20UL << 32))) {
            float dx = pTgt->mPos[0] - pCom->mPos[0];
            float dz = pTgt->mPos[2] - pCom->mPos[2];
            if (sqrtf(dx * dx + dz * dz) < 180.0f) {
                float h = (pCom->mPos[1] + pCom->m300 / 2.0f) - (pTgt->mPos[1] + pTgt->m300 / 2.0f);
                if ((h < 0.0f ? -h : h) < 60.0f) {
                    com_attack_param_init(pCom, 1, 0);
                    pCom->mpMotion_spline->frame_add_set((((pCom->m28 & 0x40000000) ? 7 : 0) << 16) | 0xa36, 64);
                    if (pCom->mCom_attack_combo_count >= 2)
                        pCom->mCom_attack_combo_count = -1;
                    pCom->mCom_attack_rno0 = 3;
                    break;
                }
            }
        }
        com_attack_param_init(pCom, 1, 1);
        pCom->mpMotion_spline->frame_add_set((((pCom->m28 & 0x40000000) ? 5 : 0) << 16) | 0xa33, 64);
        pCom->mCom_attack_type = 0;
        pCom->mCom_attack_rno0 = 1;
    case 1:
        Com_attack_tame_ck(pCom, 6, 0);
        if (frame_no_get(pCom->mpMotion_spline, 0) > 40) {
            sceVu0FVECTOR pos;
            if (pWep != 0) {
                unsigned long id;
                if (pCom->mGroup == 0) {
                    set_common_vib(&DAT_004b1ba4, pCom->m6c2, 4, 7);
                    quake_on((classSCREEN_EFFECT *)DAT_004e6980, 0, 0, 768, 60);
                    id = 0x10000600;
                } else {
                    id = 0x2e000600;
                }
                se_call_setid_com(id, (unsigned int)pCom, pWep->mGroup, pWep->mId, pCom->mPos, 0, 0, 0);
            }
            sceVu0CopyVector(pos, (float *)(pWep->me0 + 240));
            pos[1] -= 5.0f;
            Set_maul_efc(pos);
            if (pCom->mCom_attack_type != 0)
                pCom->mCom_attack_rno0 = 2;
            else
                pCom->mCom_attack_rno0 = 3;
        } else {
            HIT_WORK *pHit = get_hit_work_adr(pCom->m638, pCom->mCom_attack_work_no);
            if ((pHit->m78 & 0x8000000000000000ULL) && (pHit->m78 & 0x00f0000000000000UL)) {
                pCom->mpTarget = (classOBJ *)pHit->m88;
                pCom->mCom_attack_type = 1;
            }
        }
        break;
    case 2:
        if (pCom->mpTarget == 0 || !(pCom->mpTarget->m30 & 8) || frame_no_get(pCom->mpMotion_spline, 0) > 48) {
            pCom->mCom_attack_rno0 = 3;
        } else if (Com_attack_combo_ck(pCom, 0, 0x20000, 43, 47, 1) != 0) {
            com_attack_param_init(pCom, 1, 3);
            pCom->mpMotion_spline->frame_add_set(1461, 64);
            pCom->mCom_attack_tame_timer = -1;
            pCom->mCom_attack_rno0 = 4;
            pCom->mCondition |= 0x100UL << 32;
        } else if (pCom->mCom_attack_ctrl_trg_c & 0x20000) {
            pCom->mCom_attack_rno0 = 3;
        }
        break;
    case 3:
    case 4:
        if (pCom->mpMotion_spline->v1(0) != 0) {
            if (pCom->mCom_attack_rno0 == 4) {
                null_dir_y_hosei(pCom->mpMotion_spline, (pCom->mb2 + 0x400) & 0xfff);
                move_sub_rotate_y(pCom->mpMotion_spline, 0x400, 0);
                pCom->mpMotion_spline->frame_add_set(2560, 8256);
            }
            return 1;
        }
        break;
    }
    com_attack_param_set(pCom);
    if (pCom->mCom_attack_rno0 == 4) {
        pTgt = pCom->mpTarget;
        if (pCom->mGroup == 0 || (pTgt != 0 && pTgt->mGroup == 0)) {
            sceVu0FVECTOR pos0;
            sceVu0FVECTOR pos1;
            sceVu0CopyVector(pos0, pCom->mPos);
            sceVu0CopyVector(pos1, pTgt->mPos);
            pos0[1] += -10.0f;
            pos1[1] += -10.0f;
            set_1on1_aux_camera((classCAMERA_CTRL *)DAT_00523230, pos0, pos1, 0.8f, 1.0f, 50, 3500, 52);
        }
    }
    return 0;
}

#endif
