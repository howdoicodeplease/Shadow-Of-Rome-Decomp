// Recovered from om02.cpp: om02_move01 at 0x1b1400, 256 bytes.
// small thread: om02_move01

#ifndef RECOVERED_OM02_MOVE01_CPP
#define RECOVERED_OM02_MOVE01_CPP

// om02_move01  0x1b1400  (256 bytes)  from om02.cpp
// Opening step of object 02: plays the sound once, then turns joint 1
// toward the object's target angle. Returns 1 when the joint arrives;
// while turning the sound repeats every 90 frames.

struct _JNT_WK {
    unsigned char _pad_0[0xc0];
    short mRot[3]; // +0xc0
    unsigned char _pad_c6[0xe0 - 0xc6];
};

class classOM {
public:
    unsigned char _pad_0[0x17];
    unsigned char mRno3; // +0x17
    unsigned char _pad_18[0x90 - 0x18];
    float mPos[4]; // +0x90
    unsigned char _pad_a0[0xd0 - 0xa0];
    _JNT_WK *mpJnt; // +0xd0
    unsigned char _pad_d4[0x270 - 0xd4];
    short mTimer0; // +0x270
    unsigned char _pad_272[0x784 - 0x272];
    short mTgt_dir; // +0x784
};

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
int Dir_move_diff(short *pDir, short tgt_dir, short add_dir, int div);
void Om_jnt_make_matrix(_JNT_WK *);

int om02_move01(classOM *pOm)
{
    _JNT_WK *pJnt;
    int ret;
    short tgt_dir;

    pJnt = pOm->mpJnt;
    switch (pOm->mRno3) {
    case 0:
        pOm->mRno3 = 1;
        pOm->mTimer0 = 0;
        se_call(0x6020b00, (unsigned int)pOm, pOm->mPos, 0, 0, 0);
    case 1:
        break;
    }
    tgt_dir = pJnt[1].mRot[1];
    if (!Dir_move_diff(&tgt_dir, pOm->mTgt_dir, 8, 10)) {
        pOm->mTimer0 = 0;
        ret = 1;
    } else {
        pOm->mTimer0++;
        if (pOm->mTimer0 >= 90) {
            pOm->mTimer0 = 0;
            se_call(0x6020b00, (unsigned int)pOm, pOm->mPos, 0, 0, 0);
        }
        ret = 0;
    }
    pJnt[1].mRot[1] = tgt_dir;
    Om_jnt_make_matrix(&pJnt[1]);
    return ret;
}

#endif
