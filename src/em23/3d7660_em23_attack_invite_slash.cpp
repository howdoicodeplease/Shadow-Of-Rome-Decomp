// Recovered from em23.cpp: em23_attack_invite_slash at 0x3d7660, 880 bytes.
// big10 clean C

#ifndef RECOVERED_EM23_ATTACK_INVITE_SLASH_CPP
#define RECOVERED_EM23_ATTACK_INVITE_SLASH_CPP

// em23_attack_invite_slash at 0x3d7660: the em23 boss beckons, then lunges
// in with a slash once the target is close or the wait runs out.

class classCHARACTER;
class classEFFECT;
class classPLAYER;
class classWORK_MAN;
class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

struct EM23_SHARE {
    unsigned char _pad_0[4];
    short m4;                      // +0x04
    unsigned char _pad_6[2];
    unsigned char m8;              // +0x08
    unsigned char _pad_9[0x10 - 9];
    float m10;                     // +0x10
    short m14;                     // +0x14
    unsigned char _pad_16[0x24 - 0x16];
    unsigned char m24;             // +0x24
};

class classWEAPON {
public:
    unsigned char _pad_0[0xe0];
    float (*mpMtx)[4][4];          // +0xe0
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;              // +0x020
    unsigned char _pad_28[0xb2 - 0x28];
    short mDir_y;                          // +0x0b2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE * mpMotion_spline;  // +0x21c
    unsigned char _pad_220[0x248 - 0x220];
    float mSpd;                            // +0x248
    unsigned char _pad_24c[0x258 - 0x24c];
    float mAcc;                            // +0x258
    unsigned char _pad_25c[0x4c9 - 0x25c];
    unsigned char m4c9;                    // +0x4c9
    unsigned char _pad_4ca[0x51c - 0x4ca];
    classWEAPON * mpWeapon[2];             // +0x51c
    unsigned char _pad_524[0x71d - 0x524];
    unsigned char mAttack_hit_flag;        // +0x71d
    unsigned char _pad_71e[0x73b - 0x71e];
    unsigned char mEmnpc_rno3;             // +0x73b
};

extern EM23_SHARE * DAT_004b1fe4 __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" void com_attack_param_init(classCHARACTER *, int, int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" classEFFECT * Set_tbl_efc_pos(unsigned short, unsigned short, unsigned int, float *);
extern "C" void Set_hit_particle(float *);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" int Dir_move(short *, short, short);
extern "C" void com_attack_param_set(classCHARACTER *);
extern "C" void Pos_set(classOBJ_MODEL *, float, float, float);

void em23_attack_invite_slash(classEMNPC_CORE * pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->mEmnpc_rno3) {
    case 0:
        pEm->mEmnpc_rno3++;
        pEm->mAttack_hit_flag = 0;
        DAT_004b1fe4->m8 = 1;
        pEm->m4c9 = 0;
        if (DAT_004b1fe4->m10 < 350.0f) {
            pEm->mEmnpc_rno3++;
            com_attack_param_init((classCHARACTER *)pEm, 1, 5);
            com_wep_ex_motion_set((classCHARACTER *)pEm, 4, 189);
            pEm->mpMotion_spline->set(2663, 64);
            frame_add_set(pEm->mpMotion_spline, DAT_004b1fe4->m24 ? 384 : 256, 0);
            pEm->mCondition |= 0x80000000UL;
            pEm->mSpd = 0.0f;
            pEm->mAcc = 0.0f;
        } else {
            DAT_004b1fe4->m4 = 90;
            com_wep_ex_motion_set((classCHARACTER *)pEm, 4, 189);
            pEm->mpMotion_spline->set(2662, 64);
            frame_add_set(pEm->mpMotion_spline, DAT_004b1fe4->m24 ? 384 : 256, 0);
        }
        break;
    case 1:
        Dir_move(&pEm->mDir_y, DAT_004b1fe4->m14, 48);
        if (DAT_004b1fe4->m4) DAT_004b1fe4->m4--;
        if (DAT_004b1fe4->m10 < 300.0f || DAT_004b1fe4->m4 == 0) {
            pEm->mEmnpc_rno3++;
            com_attack_param_init((classCHARACTER *)pEm, 1, 5);
            com_wep_ex_motion_set((classCHARACTER *)pEm, 4, 189);
            pEm->mpMotion_spline->set(0xf0a67, 64);
            frame_add_set(pEm->mpMotion_spline, DAT_004b1fe4->m24 ? 384 : 256, 0);
            pEm->mCondition |= 0x80000000UL;
            pEm->mSpd = 3.0f;
            pEm->mAcc = -0.02f;
        }
        break;
    case 2:
        if (frame_no_get(pEm->mpMotion_spline, 0) >= 35) {
            pEm->mEmnpc_rno3++;
            Set_tbl_efc_pos(5, 0, 0x8000, pEm->mpWeapon[0]->mpMtx[3][3]);
            Set_hit_particle(pEm->mpWeapon[0]->mpMtx[3][3]);
        }
    case 3:
        if (seq_get(pEm->mpMotion_spline, 0) & 0x800000) {
            Dir_move(&pEm->mDir_y, DAT_004b1fe4->m14, 48);
        }
        if (pEm->mSpd) {
            Pos_set((classOBJ_MODEL *)pEm, 0.0f, 0.0f, pEm->mSpd);
            pEm->mSpd += pEm->mAcc;
            if (pEm->mSpd <= 0.0f) {
                pEm->mSpd = pEm->mAcc = 0.0f;
            }
        }
        com_attack_param_set((classCHARACTER *)pEm);
        if (pEm->mpMotion_spline->end_check(0)) {
            DAT_004b1fe4->m8 = 0;
        }
        pEm->mCondition |= 0x40000000;
        break;
    }
}

#endif
