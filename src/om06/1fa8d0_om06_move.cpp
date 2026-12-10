// Recovered from om06.cpp: om06_move at 0x1fa8d0, 292 bytes.
// big10 clean C

// Recovered from om06.cpp: om06_move at 0x1fa8d0.
// Runs the gate: waits (state 0) or, once broken (state 2), moves the
// pieces until they settle and rebuilds the matrices of joints 2 and up.
// Counts the frame and sets hit-work byte 0 from the muteki flag.

#ifndef RECOVERED_OM06_MOVE_CPP
#define RECOVERED_OM06_MOVE_CPP

struct _JNT_WK {
    unsigned char _pad_0[224];
};

struct HIT_WORK {
    unsigned char m0;
};

class classHIT {
public:
    int mCount;
    HIT_WORK *get_hit_work_adr(int id);
};

class classMODEL {
public:
    unsigned char _pad_0[0x6a];
    unsigned short mJnt_num;            // +0x6a
    unsigned char _pad_6c[0x80 - 0x6c];
    _JNT_WK *mpJnt;                     // +0x80
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;                // +0x14
    unsigned char mRno1;                // +0x15
    unsigned char mRno2;                // +0x16
    unsigned char mRno3;                // +0x17
    unsigned char _pad_18[0x50 - 0x18];
    classMODEL mModel;                  // +0x50
    unsigned char _pad_d4[0x270 - 0xd4];
    short mTimer;                       // +0x270
    unsigned char _pad_272[0x430 - 0x272];
    classHIT mHit;                      // +0x430
    unsigned char _pad_434[0x4cd - 0x434];
    signed char mMuteki;                // +0x4cd
    unsigned char _pad_4ce[0x788 - 0x4ce];
    float *mpExplode_param;             // +0x788
};

extern "C" int Om_explode_move(classMODEL *, float *, unsigned int, unsigned int);
void Om_jnt_make_matrix(_JNT_WK *);
void om06_gate_wait(classOM *);

void om06_move(classOM *pOm)
{
    classMODEL *pMod;
    _JNT_WK *pJnt;
    int i;

    switch (pOm->mRno2) {
    case 0:
        om06_gate_wait(pOm);
        break;
    case 1:
        break;
    case 2:
        pMod = &pOm->mModel;
        pJnt = pMod->mpJnt;
        if (!Om_explode_move(pMod, pOm->mpExplode_param, 2, pMod->mJnt_num - 2)) {
            pOm->mRno0 = 2;
            pOm->mRno1 = 0;
            pOm->mRno2 = 0;
            pOm->mRno3 = 0;
        }
        for (i = 2; i < pMod->mJnt_num; i++) {
            Om_jnt_make_matrix(&pJnt[i]);
        }
        break;
    }
    pOm->mTimer++;
    if (pOm->mMuteki != 0) {
        pOm->mHit.get_hit_work_adr(0)->m0 = 0;
    } else {
        pOm->mHit.get_hit_work_adr(0)->m0 = 1;
    }
}

#endif
