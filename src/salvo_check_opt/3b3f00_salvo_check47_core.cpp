// Recovered from salvo_check_opt.cpp: salvo_check47_core at 0x3b3f00, 564 bytes.
// small clean C

// salvo_check47_core at 0x3b3f00, 564 bytes. Recovered from salvo_check_opt.cpp.
// Step machine for salvo check 0x47: advance through the player's stance
// conditions (mode/step pairs at +0x620/+0x64c, then motion 185) on hits,
// with a 120-frame window for step 4. Returns 3 when the sequence fails,
// 1 when it completes (opening salvo work 7), else 0.

#ifndef RECOVERED_SALVO_CHECK47_CORE_CPP
#define RECOVERED_SALVO_CHECK47_CORE_CPP

class classCHARACTER;
class classMOTION_SPLINE {
public:
    unsigned char motion_no_get(unsigned int);
};

class SALVO_CHECK_WORK {
public:
    char pad0[2];
    signed char mStep;              // +0x2
    char pad3;
    short mTimer;                   // +0x4
};

class classSALVO_CHECK {
public:
    SALVO_CHECK_WORK *salvo_check_work_open(int, classCHARACTER *);
};

class classPLAYER {
public:
    char pad0[0x30];
    unsigned long m30;              // +0x30
    char pad38[0x21c - 0x38];
    classMOTION_SPLINE *mpMot;      // +0x21c
    char pad220[0x620 - 0x220];
    signed char m620;               // +0x620
    char pad621[0x64c - 0x621];
    signed char m64c;               // +0x64c
};

extern classPLAYER *DAT_004e6e60;
extern classSALVO_CHECK DAT_0055fd00;

int salvo_check47_core(classSALVO_CHECK *pSalvo, SALVO_CHECK_WORK *pWork, int hit_flag)
{
    classPLAYER *pPl = DAT_004e6e60;

    switch (pWork->mStep) {
    case 0:
        pWork->mStep++;
        break;
    case 1:
        if (!hit_flag)
            break;
        if (pPl->m620 == 1 && pPl->m64c == 1) {
            pWork->mStep++;
            break;
        }
        return 3;
    case 2:
        if (!hit_flag)
            break;
        if (pPl->m620 == 0 && pPl->m64c == 2) {
            pWork->mStep++;
            break;
        }
        return 3;
    case 3:
        if (!hit_flag)
            break;
        if (pPl->m620 == 1 && pPl->m64c == 3) {
            pWork->mStep++;
            pWork->mTimer = 120;
            break;
        }
        return 3;
    case 4:
        if (pPl->m620 == 0 && pPl->mpMot->motion_no_get(0) == 185) {
            pWork->mStep++;
            break;
        }
        if (pPl->m620 == 1 && pPl->m64c == 0) {
            pWork->mStep = 0;
            break;
        }
        if (--pWork->mTimer == 0)
            return 3;
        break;
    case 5:
        if (hit_flag) {
            DAT_0055fd00.salvo_check_work_open(7, 0);
            return 1;
        }
        if (pPl->m620 != 0 || pPl->mpMot->motion_no_get(0) != 185)
            return 3;
        break;
    }
    if ((pWork->mStep < 4 && pPl->m64c == -1) || (pPl->m30 & 1))
        return 3;
    return 0;
}

#endif
