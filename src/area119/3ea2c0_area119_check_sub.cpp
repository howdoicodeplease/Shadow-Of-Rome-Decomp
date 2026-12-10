// Recovered from area119.cpp: area119_check_sub at 0x3ea2c0, 328 bytes.
// inline_miner donor clone of 0x3ccea0 + constant fix

#ifndef RECOVERED_AREA119_CHECK_SUB_CPP
#define RECOVERED_AREA119_CHECK_SUB_CPP

// Sibling clone of area082_check_sub (0x3ccea0) onto area119_check_sub (0x3ea2c0) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from area082.cpp: area119_check_sub at 0x3ccea0, 328 bytes.
// one-entry area070_check_sub

// Recovered from area082.cpp: area119_check_sub at 0x3ccea0, 328 bytes.
// Room check of the anteroom 082, a one-entry version of area070_check_sub
// (0x333930): in state 1, unless the player is busy, it takes the pending
// exit: the arena door, the side door or the back door.

#ifndef RECOVERED_AREA082_CHECK_SUB_CPP
#define RECOVERED_AREA082_CHECK_SUB_CPP

class classAREA;

struct PL_WORK {
    unsigned char _pad_0[0x20];
    unsigned long long mFlag;      // +0x20
};

extern unsigned char DAT_004e69e0[];
extern short DAT_004be2e0;
extern unsigned char DAT_00552527;
extern unsigned char DAT_00552526;
extern unsigned char DAT_00552525;
extern unsigned char DAT_00552512;
extern unsigned char DAT_00507ec6;

extern "C" PL_WORK *get_pl_work_adr__13classWORK_MANFiPA4_f(void *, int, void *);
extern "C" int area_jump_req_set(classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);

void area119_check_sub(classAREA * pArea)
{
    PL_WORK * pWork;

    switch (DAT_004be2e0) {
    case 1:
        break;
    default:
        return;
    }
    pWork = get_pl_work_adr__13classWORK_MANFiPA4_f(DAT_004e69e0, 0, 0);
    if (pWork && (pWork->mFlag & 0x20000000000000ULL)) {
        return;
    }
    if (DAT_00552527) {
        unsigned char no;
        DAT_00552527 = 0;
        DAT_00507ec6 = 0;
        no = DAT_00552512;
        if (no) {
            no = no - 1;
            if (no > 6) {
                no = 0;
            }
        }
        area_jump_req_set(pArea, 4, 14, 2, no);
    } else if (DAT_00552526) {
        DAT_00552526 = 0;
        area_jump_req_set(pArea, 4, 13, 21, 255);
    } else if (DAT_00552525) {
        DAT_00552525 = 0;
        area_jump_req_set(pArea, 4, 10, 0, 255);
    }
}

#endif

#endif
