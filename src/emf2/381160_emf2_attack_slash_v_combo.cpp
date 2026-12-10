// Recovered from emf2.cpp: emf2_attack_slash_v_combo at 0x381160, 696 bytes.
// vertical slash combo

// Recovered from emf2.cpp: emf2_attack_slash_v_combo at 0x381160, 696 bytes.
// Vertical slash combo: state 0 plays motion 2628 with the first entry of a
// six-step attack parameter table.  State 1 strikes chain sparks at the
// weapon tip at frame 174, breaks off into the recovery motion on the cancel
// bit unless the combo was connected, and steps the table on each hit bit.
// State 2 ends the attack early on the cancel bit when allowed, or when the
// motion ends.  The table is a stack copy of .data 0x473a00.

#ifndef RECOVERED_EMF2_ATTACK_SLASH_V_COMBO_CPP
#define RECOVERED_EMF2_ATTACK_SLASH_V_COMBO_CPP

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0xe - 9];
    unsigned short mE;
    char pad2[0x14 - 0x10];
    short m14;
    char pad3[0x18 - 0x16];
    struct EMF2_ATK_PARAM_TBL *m18;
};

struct EMF2_ATK_PARAM_TBL {
    int mGroup;
    int mId;
};
class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_set(int frame, int blend);
};
class classWEAPON {
public:
    char pad0[0xe0];
    char *me0;
};
class classEMNPC_CORE {
public:
    char pad0[0x20];
    unsigned long long m20;
    char pad1[0xb2 - 0x28];
    short mB2;
    char pad2[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad3[0x51c - 0x220];
    classWEAPON *mpWeapon;
    char pad3b[0x71d - 0x520];
    unsigned char m71d;
    char pad4[0x73b - 0x71e];
    unsigned char m73b;
};
extern GAME_STATE *DAT_004b1ee8 __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void func_1b9b10(classEMNPC_CORE *, int, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" int func_23e470(classMOTION_SPLINE *, int);
extern "C" void Dir_move(short *, short, short);
extern "C" void func_1b9920(classEMNPC_CORE *);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void Set_chain_efc(float *);
extern "C" void Set_hit_particle(float *);

void emf2_attack_slash_v_combo(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    {
        EMF2_ATK_PARAM_TBL atk_slash_v_combo_param_tbl[6] = { { 1, 10 }, { 2, 10 }, { 1, 11 }, { 2, 11 }, { 1, 12 }, { 1, 13 } };

        switch (pEm->m73b) {
        case 0:
            pEm->m73b++;
            pEm->m71d = 0;
            DAT_004b1ee8->m8 = 1;
            DAT_004b1ee8->m18 = atk_slash_v_combo_param_tbl;
            func_1b9b10(pEm, DAT_004b1ee8->m18->mGroup, DAT_004b1ee8->m18->mId);
            com_wep_ex_motion_set(pEm, 1, 0);
            pEm->mpMotion->frame_set(2628, 64);
            *(unsigned long long *)((char *)pEm + 0x20) |= 0x80000000ULL;
            break;
        case 1:
            if ((func_23e470(pEm->mpMotion, 0) & 0x800000) != 0)
                Dir_move(&pEm->mB2, DAT_004b1ee8->m14, 64);
            if (frame_no_get(pEm->mpMotion, 0) == 174) {
                Set_chain_efc((float *)(pEm->mpWeapon->me0 + 240));
                Set_hit_particle((float *)(pEm->mpWeapon->me0 + 240));
            }
            if ((func_23e470(pEm->mpMotion, 0) & 0x10000) != 0 && !(pEm->m71d & 0x10)) {
                pEm->m73b++;
                com_wep_ex_motion_set(pEm, 1, 0);
                pEm->mpMotion->frame_set(0x280233, 64);
                break;
            }
            if ((func_23e470(pEm->mpMotion, 0) & 0x40000) != 0) {
                DAT_004b1ee8->m18++;
                func_1b9b10(pEm, DAT_004b1ee8->m18->mGroup, DAT_004b1ee8->m18->mId);
            }
            func_1b9920(pEm);
            if (pEm->mpMotion->v1(0) != 0)
                DAT_004b1ee8->m8 = 0;
            *(unsigned long long *)((char *)pEm + 0x20) |= 0x40000000ULL;
            break;
        case 2:
            if ((func_23e470(pEm->mpMotion, 0) & 0x10000) != 0
                && DAT_004b1ee8->mE != 0)
                DAT_004b1ee8->m8 = 0;
            if (pEm->mpMotion->v1(0) != 0)
                DAT_004b1ee8->m8 = 0;
            break;
        }
    }
}

#endif
