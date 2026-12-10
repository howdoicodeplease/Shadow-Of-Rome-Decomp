#ifndef RECOVERED_CTRL33_MOVE_INIT_CPP
#define RECOVERED_CTRL33_MOVE_INIT_CPP

// Recovered from ctrl33.cpp: ctrl33_move_init at 0x3e8850, 112 bytes.
// Looks up list entry (group 2, id 46, type 0) in the global classWORK_MAN
// object at 0x4e69e0 and stores its +4 word into classCTRL::mFree[0] (+0x3b0),
// or zero when the lookup fails; then increments mRno1 (+0x15).
//
// `pFree` must be computed *before* the list_search call.  That keeps the
// 0x3b0 address live across the call, so MWCC saves s0/s1 and puts
// `addiu s0,s1,0x3b0` in the jal delay; computing it after the call folds it
// into a0 and produces a 100-byte function.

class WORK_MAN_LIST {
public:
    unsigned char pad0[4];
    int m4;
};

class classWORK_MAN {
public:
    WORK_MAN_LIST *list_search(unsigned char group, unsigned char id,
                               unsigned char type, WORK_MAN_LIST *pWml);
};

extern classWORK_MAN DAT_004e69e0;

class classCTRL {
public:
    unsigned char pad0[0x15];
    unsigned char mRno1;
    unsigned char pad1[0x3b0 - 0x16];
    int mFree[32];
};

void ctrl33_move_init(classCTRL *pCtrl)
{
    int *pFree = pCtrl->mFree;
    WORK_MAN_LIST *pList = DAT_004e69e0.list_search(2, 46, 0, 0);
    if (pList != 0)
        pFree[0] = pList->m4;
    else
        pFree[0] = 0;
    pCtrl->mRno1++;
}

#endif
