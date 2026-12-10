// Recovered from npc01.cpp: Npc01_action_pick_wep at 0x278b00, 420 bytes.
// big10 clean C

// Recovered from npc01.cpp: Npc01_action_pick_wep at 0x278b00, 420 bytes.
// npc01 picks up its target weapon: if the weapon is gone or taken it ends the
// action; otherwise it equips it, plays the pick-up motion, hands the weapon
// over (status 2) at frame 97 and ends the action when the motion ends.

#ifndef RECOVERED_NPC01_ACTION_PICK_WEP_CPP
#define RECOVERED_NPC01_ACTION_PICK_WEP_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void set(unsigned int no, unsigned int attr);
};
class classWEAPON {
public:
    char pad0[0x397];
    signed char m397;               // +0x397
};
class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long mCondition;       // +0x20
    char pad1[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad2[0x550 - 0x220];
    classWEAPON *mpWeapon_exchange; // +0x550
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;       // +0x631
    char pad1[0x6a4 - 0x632];
    classWEAPON *mpWeapon_target;   // +0x6a4
};
extern "C" void frame_add_set(classMOTION_SPLINE *, int, int);
extern "C" void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void status_set(classWEAPON *, int);
extern "C" int weapon_equip_check(classEMNPC_EX *, classWEAPON *);

void Npc01_action_pick_wep(classEMNPC_EX *pNpc, classEM_CONTROLLER *pCtrl)
{
    classWEAPON *pWep = pCtrl->mpWeapon_target;

    switch (pCtrl->mTask_rno1) {
    case 0:
        if (!pWep || pWep->m397) {
            frame_add_set(pNpc->mpMotion, 0, 0);
            Human_action_end(pNpc, pCtrl);
            return;
        }
        weapon_equip_check(pNpc, pWep);
        thread_mask(pCtrl, 0);
        pNpc->mpMotion->set(0xfff0a2f, 192);
        pCtrl->mTask_rno1++;
    case 1:
        if (frame_no_get(pNpc->mpMotion, 0) < 97) {
            status_set(pNpc->mpWeapon_exchange, 2);
            pNpc->mpMotion->set(frame_no_get(pNpc->mpMotion, 0) << 16 | 0x52f, 64);
            pCtrl->mTask_rno1++;
        }
        break;
    case 2:
        if (pNpc->mpMotion->v1(0)) {
            frame_add_set(pNpc->mpMotion, 0, 0);
            Human_action_end(pNpc, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    case 3:
        break;
    }
    pNpc->mCondition |= 0x2000000000000;
}

#endif
