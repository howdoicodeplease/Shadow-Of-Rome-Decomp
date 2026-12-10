// Recovered from emf6.cpp: emf6_special_weapon_put at 0x3adbd0, 392 bytes.
// big10 clean C

// Recovered from emf6.cpp: emf6_special_weapon_put at 0x3adbd0, 392 bytes.
// emf6 puts its weapon down: it faces the player, plays the put-down
// motion, drops its right-hand weapon (status 4) and then either re-equips
// the spare weapon or ends the special move.

#ifndef RECOVERED_EMF6_SPECIAL_WEAPON_PUT_CPP
#define RECOVERED_EMF6_SPECIAL_WEAPON_PUT_CPP

class classWORK_MAN;
class classPLAYER;
class classWEAPON;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void set(unsigned int no, unsigned int attr);
};
struct EMF6_FREE {
    unsigned char pad0[8];
    unsigned char m8;               // +0x8
};
class classEMNPC_CORE {
public:
    char pad0[0x21c];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad1[0x514 - 0x220];
    classPLAYER *mpTarget;          // +0x514
    char pad2[0x51c - 0x518];
    classWEAPON *mpWeapon[3];       // +0x51c
    char pad3[0x624 - 0x528];
    signed char mCom_attack_rno0;   // +0x624
    char pad4[0x73b - 0x625];
    unsigned char mEmnpc_rno3;      // +0x73b
};

extern EMF6_FREE *DAT_004b1f58 __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;

extern "C" classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" void com_wep_ex_motion_set(classEMNPC_CORE *, int, int);
extern "C" void status_set(classWEAPON *, int);
extern "C" int Com_attack_equip_hand(classEMNPC_CORE *);

void emf6_special_weapon_put(classEMNPC_CORE *pEm)
{
    classPLAYER *pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);

    switch (pEm->mEmnpc_rno3) {
    case 0:
        pEm->mEmnpc_rno3++;
        DAT_004b1f58->m8 = 1;
        pEm->mpTarget = pPl;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->set(2570, 64);
        break;
    case 1:
        if (pEm->mpMotion->v1(0)) {
            pEm->mEmnpc_rno3++;
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->set(2571, 64);
            if (pEm->mpWeapon[0]) {
                status_set(pEm->mpWeapon[0], 4);
                pEm->mpWeapon[0] = 0;
            }
        }
        break;
    case 2:
        if (pEm->mpMotion->v1(0)) {
            if (pEm->mpWeapon[2]) {
                pEm->mEmnpc_rno3++;
                pEm->mCom_attack_rno0 = 0;
            } else {
                DAT_004b1f58->m8 = 0;
            }
        }
        break;
    case 3:
        if (Com_attack_equip_hand(pEm)) {
            DAT_004b1f58->m8 = 0;
        }
        break;
    }
}

#endif
