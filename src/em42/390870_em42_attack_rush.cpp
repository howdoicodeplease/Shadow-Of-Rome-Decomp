// Recovered from em42.cpp: em42_attack_rush at 0x390870, 944 bytes.
// big10 clean C

#ifndef RECOVERED_EM42_ATTACK_RUSH_CPP
#define RECOVERED_EM42_ATTACK_RUSH_CPP

// em42_attack_rush at 0x390870 (em42.cpp). Rush attack of the elephant:
// state 0 starts the run (attack param 0, frame 5127, 180-frame timer),
// state 1 turns towards the player until the wind-up ends, state 2 runs
// until the motion ends and the hit flag or the timer stops it, or crashes
// into a wall (frame 2570, impact sound and effect), states 3/4 wait for the
// recovery motion. The footstep sound plays on every step flag.

struct GAME_STATE {
    char pad0[4];
    short m4;
    char pad1[2];
    unsigned char m8;
    unsigned char m9;
    char pad2[0x14 - 0xa];
    short m14;
};
class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classEMNPC_CORE {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    char pad0[0x20 - 3];
    unsigned long long m20;
    char pad1[0xb2 - 0x28];
    short mB2;
    char pad2[0xe0 - 0xb4];
    unsigned int mE0;
    char pad3[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion;
    char pad4[0x4c4 - 0x220];
    unsigned int m4c4;
    char pad5[0x71d - 0x4c8];
    unsigned char m71d;
    char pad6[0x738 - 0x71e];
    char pad7[2];
    unsigned char m73a;
    unsigned char m73b;

};
extern GAME_STATE *DAT_004b1f0c __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void com_attack_param_init(classEMNPC_CORE *, int, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, int);
extern "C" void Dir_move(short *, short, short);
extern "C" void com_attack_param_set(classEMNPC_CORE *);
extern "C" void se_call_setid_com(unsigned int, void *, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);

void em42_attack_rush(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    if (DAT_004b1f0c->m4 != 0) {
        DAT_004b1f0c->m4--;
    }
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        pEm->m71d = 0;
        DAT_004b1f0c->m8 = 1;
        DAT_004b1f0c->m4 = 180;
        com_attack_param_init(pEm, 0, 0);
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(5127, 64);
        pEm->m20 |= 0x80000000;
        break;
    case 1:
        if (seq_get(pEm->mpMotion, 0) & 0x800000) {
            Dir_move(&pEm->mB2, DAT_004b1f0c->m14, 4);
        }
        com_attack_param_set(pEm);
        if (pEm->mpMotion->v1(0)) {
            pEm->m73b++;
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_add_set(2568, 64);
        }
        pEm->m20 |= 0x40000000;
        break;
    case 2:
        if (seq_get(pEm->mpMotion, 0) & 0x800000) {
            Dir_move(&pEm->mB2, DAT_004b1f0c->m14, 4);
        }
        com_attack_param_set(pEm);
        if (pEm->mpMotion->v1(0)) {
            if ((pEm->m71d & 0x10) || DAT_004b1f0c->m4 == 0) {
                pEm->m73b++;
                com_wep_ex_motion_set(pEm, 0, 0);
                pEm->mpMotion->frame_add_set(2569, 64);
            }
        } else if (pEm->m4c4 & 1) {
            pEm->m73b = 4;
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_add_set(2570, 64);
            se_call_setid_com(0x3b42090a, pEm, pEm->m1, pEm->m2, (float *)(pEm->mE0 + 1520), 0, 0, 0);
            Set_all_tbl_efc_pos(53, 0x8000, (float *)(pEm->mE0 + 1520));
        }
        pEm->m20 |= 0x40000000;
        break;
    case 3:
        if (pEm->mpMotion->v1(0)) {
            DAT_004b1f0c->m8 = 0;
        }
        pEm->m20 |= 0x40000000;
        break;
    case 4:
        if (pEm->mpMotion->v1(0)) {
            DAT_004b1f0c->m9 = 48;
            *(int *)((char *)pEm + 0x738) = 2;
        }
        pEm->m20 |= 0x40000000;
        break;
    }
    if (pEm->m71d & 1) {
        se_call_setid_com(0x3642090a, pEm, pEm->m1, pEm->m2, (float *)(pEm->mE0 + 1520), 0, 0, 0);
    }
}

#endif
