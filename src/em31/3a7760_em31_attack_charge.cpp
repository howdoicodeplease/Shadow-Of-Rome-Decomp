// Recovered from em31.cpp: em31_attack_charge at 0x3a7760, 936 bytes.
// big10 clean C

#ifndef RECOVERED_EM31_ATTACK_CHARGE_CPP
#define RECOVERED_EM31_ATTACK_CHARGE_CPP

// Recovered from em31.cpp: em31_attack_charge at 0x3a7760.
#ifndef RECOVERED_em31_attack_charge_CPP
#define RECOVERED_em31_attack_charge_CPP

struct EM31_WORK {
    unsigned char _pad_0[4];
    short m4;                       // +0x04
    unsigned char _pad_6[2];
    unsigned char m8;               // +0x08
    unsigned char _pad_9[3];
    unsigned char mc;               // +0x0c
    unsigned char md;               // +0x0d
    unsigned char _pad_e[2];
    float m10;                      // +0x10
    short m14;                      // +0x14
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, unsigned int attr);
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0xb2 - 0x28];
    short mDir;                     // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x71d - 0x220];
    unsigned char mAttack_hit_flag; // +0x71d
    unsigned char _pad_71e[0x73b - 0x71e];
    unsigned char mRno3;            // +0x73b
};

extern EM31_WORK *DAT_004b1f4c __attribute__((section(".sdata")));
extern "C" void com_attack_param_init(classEMNPC_CORE *, int, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_CORE *, int, int);
extern "C" int seq_get(classMOTION_SPLINE *, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void Dir_move(short *, short, short);
extern "C" void com_attack_param_set(classEMNPC_CORE *);

void em31_attack_charge(classEMNPC_CORE *pEm)
{
    switch (pEm->mRno3) {
    case 0:
        pEm->mRno3++;
        pEm->mAttack_hit_flag = 0;
        DAT_004b1f4c->m8 = 1;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->set(2744, 64);
        break;
    case 1:
        Dir_move(&pEm->mDir, DAT_004b1f4c->m14, 64);
        if (pEm->mpMotion->end_check(0)) {
            pEm->mRno3++;
            DAT_004b1f4c->m4 = 120;
            com_attack_param_init(pEm, 1, 17);
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->set(2612, 64);
            pEm->mCondition |= 0x80000000;
        }
        break;
    case 2:
        Dir_move(&pEm->mDir, DAT_004b1f4c->m14, 64);
        if (DAT_004b1f4c->m4) {
            DAT_004b1f4c->m4--;
        } else {
            DAT_004b1f4c->md = 0;
            DAT_004b1f4c->mc = 0;
            DAT_004b1f4c->m8 = 0;
        }
        if (DAT_004b1f4c->m10 < 450.0f) {
            pEm->mRno3++;
            com_attack_param_init(pEm, 1, 17);
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->set(0xf0541, 64);
            pEm->mCondition |= 0x80000000;
            break;
        }
        pEm->mCondition |= 0x40000000;
        break;
    case 3:
        if (seq_get(pEm->mpMotion, 0) & 0x800000) {
            Dir_move(&pEm->mDir, DAT_004b1f4c->m14, 64);
        }
        com_attack_param_set(pEm);
        if (frame_no_get(pEm->mpMotion, 0) == 35 && (pEm->mAttack_hit_flag & 0x10)) {
            pEm->mRno3++;
            com_attack_param_init(pEm, 1, 18);
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->set(75, 64);
            pEm->mCondition |= 0x80000000;
            break;
        }
        if (pEm->mpMotion->end_check(0)) {
            DAT_004b1f4c->md = 0;
            DAT_004b1f4c->mc = 0;
            DAT_004b1f4c->m8 = 0;
        }
        pEm->mCondition |= 0x40000000;
        break;
    case 4:
        if (seq_get(pEm->mpMotion, 0) & 0x800000) {
            Dir_move(&pEm->mDir, DAT_004b1f4c->m14, 64);
        }
        com_attack_param_set(pEm);
        if (pEm->mpMotion->end_check(0)) {
            DAT_004b1f4c->md = 0;
            DAT_004b1f4c->mc = 0;
            DAT_004b1f4c->m8 = 0;
        }
        pEm->mCondition |= 0x40000000;
        break;
    }
}

#endif

#endif
