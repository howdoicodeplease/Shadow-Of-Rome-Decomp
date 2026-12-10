// Same-file build with a never-called double-maths stand-in function
// (zz_unit_double_state / *_unit_double_state, passed as --callee) that
// recreates the unit state where an earlier function of the original
// file did double maths (TOOLS.md section 6, a0/a1 rule). Approved by
// saeid on 2026-12-07.

// Unit state: the retail c_efc16.cpp unit had compiled a function with two-operand
// double arithmetic before this one.  From then on CodeWarrior keeps a0/a1
// away from ordinary temporaries in every later function of the unit that
// uses the double helpers.  This stand-in puts the compiler in the same
// state; it is never called and is not part of the compared code.
double zz_unit_double_state(double a, double b)
{
    return a * b;
}

// Recovered from c_efc16.cpp: efc1600_move at 0x2e79c0, 1404 bytes.
// efc1600_move
// NOT byte-exact yet: 130 words, 1356 vs 1404 bytes. Full state machine,
// packet fill and VU setup recovered. Remaining: the mSize->float
// conversion idiom (retail lhu + andi 0xffff + mtc1 + cvt.s.w) and the
// late-block constant hoisting that follows from it.

#ifndef RECOVERED_EFC1600_MOVE_CPP
#define RECOVERED_EFC1600_MOVE_CPP

// Recovered from efc16.cpp: classEFC16::efc1600_move at 0x2e79c0, 1404
// bytes. A fountain of sparks at a joint. It ends once the object is gone,
// hidden or no longer flagged for it, and is shown while the object is drawn.
// The effect fades in on frames the joint's flag bit is set, fades out
// otherwise, and emits a packet on flagged frames while its strength is
// positive. Each packet carries the effect colour, a random rotation and one
// of two patterns, a random vertical offset, a position on the joint, and a
// random spread vector. The packets are moved every frame.

#include "include/vu0.h"

class classEFFECT;
class classEFC_PCKT_SYS;

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[7];
    unsigned char m7;              // +0x07
    unsigned int m8;               // +0x08
    unsigned char _pad_c[4];
    unsigned char mFlag;           // +0x10
    unsigned char mWait;           // +0x11
    unsigned char mType;           // +0x12
    unsigned char _pad_13;
    unsigned int * mpSeq;          // +0x14
    unsigned int mRgba;            // +0x18
    unsigned int mRot;             // +0x1c
    sceVu0FVECTOR mPos;            // +0x20
    sceVu0FVECTOR mSpd;            // +0x30
};

class classOBJ_MODEL {
public:
    unsigned char mFlag;           // +0x00
    unsigned char _pad_1[0xe0 - 1];
    float (*mpMtx)[4][4];          // +0xe0
    unsigned char _pad_e4[0x181 - 0xe4];
    unsigned char mDisp;           // +0x181
    unsigned char _pad_182[0x320 - 0x182];
    unsigned int mEfc_flag;        // +0x320
};

class classEFC16 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[6];
    unsigned int * mpEfd;          // +0x18
    unsigned char _pad_1c[4];
    unsigned int mRgba;            // +0x20
    unsigned short mSize;          // +0x24
    unsigned char _pad_26[0x2c - 0x26];
    unsigned char mRno0;           // +0x2c
    unsigned char _pad_2d[0x38 - 0x2d];
    classEFC_PCKT_SYS * mpSys;     // +0x38
    unsigned char _pad_3c[4];
    classOBJ_MODEL * mpObj;        // +0x40
    unsigned char _pad_44[0x78 - 0x44];
    float m78;                     // +0x78
    unsigned char _pad_7c[0x90 - 0x7c];
    sceVu0FVECTOR mOfs;            // +0x90
    unsigned char mJnt_no;         // +0xa0
    unsigned char _pad_a1[2];
    unsigned char mEnd_flag;       // +0xa3
    unsigned char mBit;            // +0xa4
    unsigned char _pad_a5[3];
    float mA8;                     // +0xa8
    unsigned int mMask;            // +0xac
    void efc1600_move(void);
};

extern unsigned int DAT_004e481c;
extern unsigned int DAT_004ecd34;
extern float DAT_004272f0[];

extern "C" unsigned int packet_malloc(classEFFECT *, unsigned char, unsigned short, unsigned int);
extern "C" EFC_PCKT_POLYGON * call(classEFC_PCKT_SYS *);
extern "C" unsigned int FUN_0012b880(float);
extern "C" unsigned int FUN_0012bd78(unsigned long long, unsigned int);
extern "C" float FUN_0012c438(unsigned int);
extern "C" void efc1600_pckt_move(void);
extern "C" unsigned int move(classEFC_PCKT_SYS *, void *);

// Shared pseudo-random seed, stepped in place as one assignment expression.
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

#define SPR      ((float *)0x70000000)
#define SPR_ROT  ((float (*)[4])0x70000200)
#define SPR_RATE (*(float *)0x700002e0)

void classEFC16::efc1600_move(void)
{
    classEFC_PCKT_SYS * pSys;
    EFC_PCKT_POLYGON * pPckt;
    unsigned int result;

    if (!mEnd_flag) {
        if (mpObj) {
            if ((mpObj->mFlag & 0x18) || (mpObj->mEfc_flag & (1 << (mBit + 4))) ||
                !(DAT_004e481c & mMask)) {
                mEnd_flag = 1;
            }
            if (!mpObj->mDisp) {
                mStatus &= 0xfffe;
            } else {
                mStatus |= 1;
            }
        } else {
            mEnd_flag = 1;
        }
    } else {
        mStatus |= 1;
    }
    switch (mRno0) {
    case 0:
        if (!packet_malloc((classEFFECT *)this, 4, 24, 0)) {
            mStatus |= 0x8000;
            return;
        }
        mRno0 = 1;
    case 1:
        if (mEnd_flag) {
            mRno0 = 2;
            break;
        }
        if (mpObj->mEfc_flag & (1 << mBit)) {
            m78 += 0.1 * mA8;
            if (m78 > mA8) {
                m78 = mA8;
            }
        } else {
            m78 -= 0.1f * mA8;
            if (m78 < 0.0f) {
                m78 = 0.0f;
            }
        }
        if (!(DAT_004ecd34 & 1)) {
            break;
        }
        if (m78 <= 0.0f) {
            break;
        }
        pSys = mpSys;
        sceVu0CopyMatrix(SPR_ROT, mpObj->mpMtx[mJnt_no]);
        if (!(pPckt = call(pSys))) {
            break;
        }
        pPckt->m7 = 1;
        pPckt->mType = 1;
        pPckt->mRgba = mRgba;
        pPckt->mRot = mSize + (RAND_STEP() & 0xfff0000);
        pPckt->mFlag = 1;
        pPckt->mpSeq = mpEfd + mpEfd[(RAND_STEP() & 1) + 7];
        pPckt->mWait = ((unsigned char *)pPckt->mpSeq)[2];
        SPR[0] = 0.0f;
        SPR[1] = 0.0f;
        SPR[2] = m78 + 0.4f * mA8 * DAT_004272f0[RAND_STEP() & 0x3f];
        SPR[3] = 0.0f;
        sceVu0ApplyMatrix(pPckt->mSpd, SPR_ROT, SPR);
        sceVu0ApplyMatrix(SPR, SPR_ROT, mOfs);
        SPR_RATE = Vu0IntToFloat(mSize) / 2.0f;
        SPR[4] = SPR_RATE * (DAT_004272f0[RAND_STEP() & 0x3f] - 0.5f);
        SPR[5] = SPR_RATE * (DAT_004272f0[(RAND_STEP() >> 6) & 0x3f] - 0.5f);
        SPR[6] = SPR_RATE * (DAT_004272f0[(RAND_STEP() >> 12) & 0x3f] - 0.5f);
        SPR[7] = 0.0f;
        sceVu0AddVector(pPckt->mPos, SPR, SPR + 4);
        break;
    case 2:
        break;
    }
    if (!move(mpSys, (void *)efc1600_pckt_move) && mEnd_flag) {
        mStatus |= 0x8000;
        return;
    }
}

#endif
