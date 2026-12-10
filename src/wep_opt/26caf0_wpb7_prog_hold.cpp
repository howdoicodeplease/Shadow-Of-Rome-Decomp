// Recovered from wep_opt.cpp: wpb7_prog_hold at 0x26caf0, 368 bytes.
// small thread clean C

#ifndef RECOVERED_WPB7_PROG_HOLD_CPP
#define RECOVERED_WPB7_PROG_HOLD_CPP

// wpb7_prog_hold  0x26caf0  (368 bytes)  from wep_opt.cpp
// Weapon b7 while held: on entry sets the hold position (killing the weapon
// when that fails) and the timers; then counts down until the owner drops
// it, shows it fully, and finally fades it out with semi transparency and
// kills it.

class classWORK_CORE {
public:
    unsigned char mFlag;            // +0x0
};

class classMODEL_BASE {
public:
    unsigned char _pad_0[1];
    void set_parts_all_semi(unsigned long Alpha, unsigned int Alpha_level);
};

class classWEAPON {
public:
    unsigned char _pad_0[0x15];
    unsigned char mRno1;            // +0x15
    unsigned char _pad_16[0x3a];
    classMODEL_BASE mModel;         // +0x50
    unsigned char _pad_51[0x270 - 0x51];
    short mTimer0;                  // +0x270
    short mTimer1;                  // +0x272
    unsigned char _pad_274[0x384 - 0x274];
    classWORK_CORE *mpOwner;        // +0x384
    unsigned char _pad_388[0x4fa - 0x388];
    unsigned char mAlpha;           // +0x4fa

    int hold_pos_set(int jnt_no);
    void weapon_move_kill(void);
};

void wpb7_prog_hold(classWEAPON *pWep)
{
    switch (pWep->mRno1) {
    case 0:
        if (pWep != (classWEAPON *)pWep->mpOwner) {
            if (pWep->hold_pos_set(1)) {
                pWep->mTimer0 = 128;
            } else {
                pWep->weapon_move_kill();
            }
        } else {
            pWep->mTimer0 = 512;
        }
        pWep->mTimer1 = 3;
        pWep->mRno1++;
        break;
    case 1:
        if (pWep->mpOwner != 0 && (pWep->mpOwner->mFlag & 8)) {
            pWep->weapon_move_kill();
            break;
        }
        if (pWep->mTimer1 > 0) {
            if (--pWep->mTimer1 == 0) {
                pWep->mAlpha = 255;
            }
        } else if (pWep->mTimer0 > 0) {
            if (--pWep->mTimer0 == 0) {
                pWep->mTimer0 = 128;
                pWep->mRno1++;
            }
        }
        break;
    case 2:
        pWep->mModel.set_parts_all_semi(((unsigned long)pWep->mTimer0 << 32) | 100, 32);
        if (pWep->mTimer0-- == 0) {
            pWep->weapon_move_kill();
        }
        break;
    }
}

#endif
