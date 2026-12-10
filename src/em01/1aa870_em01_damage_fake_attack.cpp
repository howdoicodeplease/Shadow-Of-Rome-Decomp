// Recovered from em01.cpp: em01_damage_fake_attack at 0x1aa870, 212 bytes.
// Fake attack: state 0 calls func_2485c0(36) and the DAT_004e7ce0 effect; state 1 runs com_wep_motion_set, func_23e230, damage_quit and ctrl_resume on the +0xa00 target.

#ifndef RECOVERED_EM01_DAMAGE_FAKE_ATTACK_CPP
#define RECOVERED_EM01_DAMAGE_FAKE_ATTACK_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classEMNPC_EX {
public:
    char pad0[0x21c];
    classMOTION_SPLINE *mpMotion;
    char pad1[0x739 - 0x220];
    unsigned char m739;
    char pad2[0xa00 - 0x73a];
    unsigned int mA00;
};
extern char DAT_004e7ce0 __attribute__((section(".data")));
extern "C" void func_2485c0(classEMNPC_EX *, int, int, int);
extern "C" void func_1d3e20(void *, classEMNPC_EX *, int, int);
extern "C" int func_2484f0(classEMNPC_EX *);
extern "C" void com_wep_motion_set(classEMNPC_EX *);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void damage_quit(classEMNPC_EX *, int);
extern "C" void ctrl_resume(void *);

void em01_damage_fake_attack(classEMNPC_EX *pEm)
{
    void *target = (void *)pEm->mA00;
    switch (pEm->m739) {
    case 0:
        func_2485c0(pEm, 36, 0, 0);
        func_1d3e20(&DAT_004e7ce0, pEm, 0, 60);
        pEm->m739++;
    case 1:
        if (func_2484f0(pEm) != 0) {
            com_wep_motion_set(pEm);
            func_23e230(pEm->mpMotion, 0, 0);
            damage_quit(pEm, 1);
            ctrl_resume(target);
            pEm->m739++;
        }
        break;
    case 2:
        break;
    }
}

#endif
