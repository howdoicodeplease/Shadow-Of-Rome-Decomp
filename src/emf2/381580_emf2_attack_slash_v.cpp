// Recovered from emf2.cpp: emf2_attack_slash_v at 0x381580, 608 bytes.
// group3 clean C

#ifndef RECOVERED_EMF2_ATTACK_SLASH_V_CPP
#define RECOVERED_EMF2_ATTACK_SLASH_V_CPP

// emf2_attack_slash_v at 0x381580, 608 bytes (emf2.cpp).
// emf2 vertical slash, chaining into a second swing at frame 55; the
// chain effect and hit sparks fire at frame 174.

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0xe - 9];
    unsigned short mE;
    char pad2[0x14 - 0x10];
    short m14;
};
class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
    unsigned int frame_no_get(unsigned int no);
};
struct WEP_MODEL {
    char pad0[0xf0];
    float mPos[4];
};
struct WEAPON {
    char pad0[0xe0];
    WEP_MODEL *mpModel;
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
    WEAPON *m51c;
    char pad3a[0x71d - 0x520];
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
extern "C" void Set_chain_efc(float *);
extern "C" void Set_hit_particle(float *);

void emf2_attack_slash_v(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        pEm->m71d = 0;
        DAT_004b1ee8->m8 = 1;
        func_1b9b10(pEm, 1, 23);
        com_wep_ex_motion_set(pEm, 1, 0);
        pEm->mpMotion->frame_add_set(2611, 64);
        *(unsigned long long *)((char *)pEm + 0x20) |= 0x80000000ULL;
        break;
    case 1:
        if ((func_23e470(pEm->mpMotion, 0) & 0x800000) != 0)
            Dir_move(&pEm->mB2, DAT_004b1ee8->m14, 64);
        func_1b9920(pEm);
        if (pEm->mpMotion->frame_no_get(0) == 55) {
            func_1b9b10(pEm, 1, 13);
            com_wep_ex_motion_set(pEm, 1, 0);
            pEm->mpMotion->frame_add_set(0x9a1444, 64);
        }
        if (pEm->mpMotion->frame_no_get(0) == 174) {
            Set_chain_efc(pEm->m51c->mpModel->mPos);
            Set_hit_particle(pEm->m51c->mpModel->mPos);
        }
        if (pEm->mpMotion->v1(0) != 0)
            DAT_004b1ee8->m8 = 0;
        *(unsigned long long *)((char *)pEm + 0x20) |= 0x40000000ULL;
        break;
    case 2:
        if ((func_23e470(pEm->mpMotion, 0) & 0x800000) != 0)
            Dir_move(&pEm->mB2, DAT_004b1ee8->m14, 64);
        func_1b9920(pEm);
        if ((func_23e470(pEm->mpMotion, 0) & 0x10000) != 0
            && DAT_004b1ee8->mE != 0)
            DAT_004b1ee8->m8 = 0;
        if (pEm->mpMotion->v1(0) != 0)
            DAT_004b1ee8->m8 = 0;
        *(unsigned long long *)((char *)pEm + 0x20) |= 0x40000000ULL;
        break;
    }
}

#endif
