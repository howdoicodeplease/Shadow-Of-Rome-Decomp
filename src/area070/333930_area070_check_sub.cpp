// Recovered from area070.cpp: area070_check_sub at 0x333930, 620 bytes.
// area070_check_sub

#ifndef RECOVERED_AREA070_CHECK_SUB_CPP
#define RECOVERED_AREA070_CHECK_SUB_CPP

// area070_check_sub at 0x333930, 620 bytes (area070.cpp). Room check of the
// anteroom 070: picks the follow-up scene and the jump targets of the current
// entry, then (unless the player is busy) takes the pending exit: the arena
// door (setting the next scene and the arena number), the side door or the
// back door.

class classAREA {
public:
    unsigned char _pad_0[0x54];
    int mJump_no;                  // +0x54
};

struct PL_WORK {
    unsigned char _pad_0[0x20];
    unsigned long long mFlag;      // +0x20
};

extern unsigned char DAT_004e69e0[];
extern short DAT_004be2e0;
extern unsigned short DAT_004be2e6;
extern unsigned char DAT_00552527;
extern unsigned char DAT_00552526;
extern unsigned char DAT_00552525;
extern unsigned char DAT_00552512;
extern short DAT_004f5740;
extern unsigned char DAT_00507ec6;

extern "C" PL_WORK *get_pl_work_adr__13classWORK_MANFiPA4_f(void *, int, void *);
extern "C" int area_jump_req_set(classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);

void area070_check_sub(classAREA * pArea)
{
    unsigned short next;
    unsigned char side;
    unsigned char arena;
    PL_WORK * pWork;

    switch (DAT_004be2e0) {
    case 1:
        next = 3;
        side = 0;
        arena = 0;
        break;
    case 2:
        next = 3;
        side = 0;
        arena = 0;
        break;
    case 6:
        side = 1;
        next = 8;
        arena = side;
        break;
    case 7:
        side = 1;
        next = 8;
        arena = side;
        break;
    case 9:
        side = 3;
        next = 11;
        arena = side;
        break;
    case 10:
        side = 3;
        next = 11;
        arena = side;
        break;
    case 12:
        side = 5;
        next = 14;
        arena = side;
        break;
    case 13:
        side = 5;
        next = 14;
        arena = side;
        break;
    case 15:
        side = 6;
        next = 17;
        arena = side;
        break;
    case 16:
        side = 6;
        next = 17;
        arena = side;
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
        DAT_004be2e6 = next;
        DAT_00552527 = 0;
        pArea->mJump_no = DAT_004f5740;
        DAT_00507ec6 = 0;
        no = DAT_00552512;
        if (no) {
            no = no - 1;
            if (no > 6) {
                no = 0;
            }
        }
        area_jump_req_set(pArea, 4, 14, arena, no);
    } else if (DAT_00552526) {
        DAT_00552526 = 0;
        area_jump_req_set(pArea, 4, 13, side, 255);
    } else if (DAT_00552525) {
        DAT_00552525 = 0;
        area_jump_req_set(pArea, 4, 10, 0, 255);
    }
}

#endif
