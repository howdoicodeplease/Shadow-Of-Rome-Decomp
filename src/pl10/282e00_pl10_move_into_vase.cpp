// Recovered from pl10.cpp: pl10_move_into_vase at 0x282e00, 1064 bytes.
// fable2 clean C

// Recovered from pl10.cpp: pl10_move_into_vase at 0x282e00, 1064 bytes.
// pl10 hiding inside a vase: stand or crouch idle, switch between the two,
// and shuffle round with the left stick while the vase turns with it.

#ifndef RECOVERED_PL10_MOVE_INTO_VASE_CPP
#define RECOVERED_PL10_MOVE_INTO_VASE_CPP

class classPAD;

class classMOTION_BASE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classPLAYER {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;                   // +0x016
    unsigned char mRno3;                   // +0x017
    unsigned char _pad_18[8];
    unsigned long mCondition;              // +0x020
    unsigned char _pad_28[0xb2 - 0x28];
    short mDir_y;                          // +0x0b2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_BASE * mpMotion;           // +0x21c
    unsigned char _pad_220[0x6c2 - 0x220];
    unsigned char mPad_no;                 // +0x6c2
};

extern unsigned int DAT_005233a4;
extern classPAD DAT_004bc400;
extern unsigned char DAT_0055140d;

extern "C" void analog_cross_get(classPAD *, int, int, short *, short *, short);
extern "C" int Pl_crouch_ck(classPLAYER *);
extern "C" int Pl_walk_ck(classPLAYER *);
extern "C" int Pl_run_ck(classPLAYER *);
extern "C" int Pl_crouch_walk_ck(classPLAYER *);

#define ABS(x) ((x) < 0 ? -(x) : (x))

unsigned int pl10_move_into_vase(classPLAYER *pPl)
{
    short analog_x;
    short analog_y;

    DAT_005233a4 = 0;
    analog_cross_get(&DAT_004bc400, pPl->mPad_no, 0, &analog_x, &analog_y, 64);
    if (DAT_0055140d & 1) {
        analog_x = -analog_x;
    }
    switch (pPl->mRno2) {
    case 0:
        pPl->mRno2++;
    case 1:
        if (pPl->mRno3 == 0) {
            pPl->mpMotion->set(2560, 80);
        }
        else {
            pPl->mpMotion->set(2591, 80);
        }
        pPl->mRno2++;
    case 2:
        if (pPl->mRno3 == 0) {
            if (Pl_crouch_ck(pPl)) {
                pPl->mpMotion->set(2590, 0x40000);
                pPl->mRno2++;
            }
            else if (Pl_walk_ck(pPl) || Pl_run_ck(pPl)) {
                if ((float)ABS(analog_x) > 2.0f) {
                    pPl->mpMotion->set(2561, 0);
                    pPl->mRno2 += 2;
                }
            }
        }
        else {
            if (!Pl_crouch_ck(pPl)) {
                pPl->mpMotion->set(0xfff0a1e, 0x40080);
                pPl->mRno2++;
            }
            else if (Pl_crouch_walk_ck(pPl)) {
                if ((float)ABS(analog_x) > 2.0f) {
                    pPl->mpMotion->set(2592, 0);
                    pPl->mRno2 += 3;
                }
            }
        }
        break;
    case 3:
        if (pPl->mpMotion->end_check(0)) {
            pPl->mRno2 = 1;
            pPl->mRno3 ^= 1;
        }
        break;
    case 4:
        if ((Pl_walk_ck(pPl) || Pl_run_ck(pPl)) && (float)ABS(analog_x) > 2.0f) {
            pPl->mDir_y = (pPl->mDir_y - (short)(float)analog_x / 3) & 0xfff;
        }
        else {
            pPl->mRno2 = 1;
        }
        break;
    case 5:
        if (Pl_crouch_walk_ck(pPl) && (float)ABS(analog_x) > 2.0f) {
            pPl->mDir_y = (pPl->mDir_y - (short)(float)analog_x / 3) & 0xfff;
        }
        else {
            pPl->mRno2 = 1;
        }
        break;
    }
    if (pPl->mRno3) {
        pPl->mCondition |= 0x80;
    }
    pPl->mCondition |= 0x20001;
    return 0;
}

#endif
