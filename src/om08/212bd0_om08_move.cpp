// Recovered from om08.cpp: om08_move at 0x212bd0, 648 bytes.
// om08_move; pJnt assigned before pOf

#ifndef RECOVERED_OM08_MOVE_CPP
#define RECOVERED_OM08_MOVE_CPP

struct _JNT_WK {
    unsigned char _pad_0[0x38];
    float mScale;                   // +0x38
    unsigned char _pad_3c[0x84];
    short mRot[3];                  // +0xc0
    unsigned char _pad_c6[0x1a];
};

struct OM08_FREE {
    short mTimer[3];                // +0x0
};

class classOM {
public:
    unsigned char _pad_0[0xd0];
    _JNT_WK *mpJnt;                 // +0xd0
    unsigned char _pad_d4[0x780 - 0xd4];
    unsigned char mOm_free[32];     // +0x780
};

extern unsigned int DAT_004ec270;

extern "C" float FUN_0011f6b0(float);
void Om_jnt_make_matrix(_JNT_WK *);

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

void om08_move(classOM *pOm)
{
    OM08_FREE *pOf;
    _JNT_WK *pJnt;

    pJnt = pOm->mpJnt;
    pOf = (OM08_FREE *)pOm->mOm_free;

    pOf->mTimer[0] += (short)((RAND_STEP() & 0xf) + 48);
    pOf->mTimer[1] += (short)((RAND_STEP() & 0xf) + 96);
    pOf->mTimer[2] += (short)((RAND_STEP() & 0xf) + 32);
    pJnt[0].mRot[0] = (short)(80.0f * FUN_0011f6b0(3.1415927f * (float)((pOf->mTimer[0] >> 2) & 0xfff) / 2048.0f));
    pJnt[1].mRot[1] = (short)(100.0f * FUN_0011f6b0(3.1415927f * (float)((pOf->mTimer[1] >> 2) & 0xfff) / 2048.0f));
    pJnt[1].mRot[2] = (short)(40.0f * FUN_0011f6b0(3.1415927f * (float)((pOf->mTimer[2] >> 2) & 0xfff) / 2048.0f));
    pJnt[1].mScale = 20.0f * (1.0f + FUN_0011f6b0(3.1415927f * (float)((pOf->mTimer[2] >> 1) & 0xfff) / 2048.0f));
    Om_jnt_make_matrix(&pJnt[0]);
    Om_jnt_make_matrix(&pJnt[1]);
}

#endif
