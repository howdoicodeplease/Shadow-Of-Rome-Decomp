// Recovered from om02.cpp: om02_move03 at 0x1b0b10, 252 bytes.
// small thread: om02_move03

#ifndef RECOVERED_OM02_MOVE03_CPP
#define RECOVERED_OM02_MOVE03_CPP

// om02_move03  0x1b0b10  (252 bytes)  from om02.cpp
// Closing step of object 02: plays the sound once, then winds joints 2 and
// 3 back by 4 per frame until they reach 0 while joint 1 turns back to
// rest. Returns 1 once joint 1 has reached its rest angle.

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
};

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
int Dir_move_diff(short *pDir, short tgt_dir, short add_dir, int div);
void Om_jnt_make_matrix(_JNT_WK *);

int om02_move03(classOM *pOm)
{
    _JNT_WK *pJnt;
    int ret;

    pJnt = pOm->mpJnt;
    switch (pOm->mRno3) {
    case 0:
        pOm->mTimer0 = 0;
        pOm->mRno3 = 1;
        se_call(0x6020b00, (unsigned int)pOm, pOm->mPos, 0, 0, 0);
    case 1:
        pJnt[2].mRot[0] -= 4;
        pJnt[3].mRot[0] -= 4;
        if (pJnt[2].mRot[0] < 5) {
            pOm->mTimer0 = 0;
            pJnt[2].mRot[0] = 0;
            pJnt[3].mRot[0] = 0;
        }
        ret = Dir_move_diff(&pJnt[1].mRot[1], 0, 8, 10);
        if (!ret)
            ret = 1;
        else
            ret = 0;
        break;
    }
    Om_jnt_make_matrix(&pJnt[1]);
    Om_jnt_make_matrix(&pJnt[2]);
    Om_jnt_make_matrix(&pJnt[3]);
    return ret;
}

#endif
