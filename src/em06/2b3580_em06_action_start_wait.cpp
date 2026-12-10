// Recovered from em06.cpp: em06_action_start_wait at 0x2b3580, 368 bytes.
// em06_action_start_wait: switch fallthrough 0->1, byte motion table

#ifndef RECOVERED_EM06_ACTION_START_WAIT_CPP
#define RECOVERED_EM06_ACTION_START_WAIT_CPP

// em06_action_start_wait (0x2b3580): opening wait of the em06 racer.
// Step 0 plays one of five idle motions in turn (DAT_004b1420 indexed by
// a shared counter); step 1 waits until timer 0 drops under 180, equips
// weapon 19 when allowed and none is held, and starts the ready motion;
// step 2 flags the action end once that motion ends.

class classWEAPON;
class classCHARACTER;

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

struct EM06_FREE {
    unsigned char _pad_0[0x18];
    classWEAPON * mpWeapon;                // +0x18
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;              // +0x020
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE * mpMotion_spline;  // +0x21c
    unsigned char _pad_220[0x240 - 0x220];
    float mSpd_x;                          // +0x240
    unsigned char _pad_244[0x270 - 0x244];
    short mTimer0;                         // +0x270
    unsigned char _pad_272[0x9a0 - 0x272];
    unsigned char mEmnpc_free[0x40];       // +0x9a0
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x631];
    unsigned char mTask_rno1;              // +0x631
    unsigned char _pad_632[0x698 - 0x632];
    signed char mAction_end_flag;          // +0x698
};

extern unsigned char DAT_004b1420[] __attribute__((section(".sdata")));
extern unsigned char DAT_004b1d88 __attribute__((section(".sdata")));
extern unsigned char DAT_004b1d7c __attribute__((section(".sdata")));

extern "C" classWEAPON * weapon_equip(classCHARACTER *, int, int, int, int, void *, int);

void em06_action_start_wait(classEMNPC_EX * pEm, classEM_CONTROLLER * pEmctrl)
{
    EM06_FREE * pFree = (EM06_FREE *)pEm->mEmnpc_free;

    switch (pEmctrl->mTask_rno1) {
    case 0:
        pEm->mpMotion_spline->set((DAT_004b1420[DAT_004b1d88] + 0xf0) | 0xa00, 64);
        DAT_004b1d88++;
        if (DAT_004b1d88 > 4) {
            DAT_004b1d88 = 0;
        }
        pEmctrl->mTask_rno1 = 1;
    case 1:
        pEm->mpMotion_spline->end_check(0);
        if (pEm->mTimer0 < 180) {
            if (!DAT_004b1d7c && !pFree->mpWeapon) {
                pFree->mpWeapon = weapon_equip((classCHARACTER *)pEm, 19, 0, 0, 0, 0, -1);
            }
            pEm->mpMotion_spline->set(0xa00, 64);
            pEmctrl->mTask_rno1 = 2;
        }
        break;
    case 2:
        if (pEm->mpMotion_spline->end_check(0)) {
            pEmctrl->mAction_end_flag = 1;
        }
        break;
    }
    pEm->mCondition |= 1;
    pEm->mSpd_x = 0.0f;
}

#endif
