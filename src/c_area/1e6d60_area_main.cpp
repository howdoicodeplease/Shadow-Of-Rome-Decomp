// Recovered from c_area.cpp: area_main at 0x1e6d60, 1264 bytes.
// classAREA::area_main: per-frame area work and pending requests

// area_main at 0x1e6d60, 1264 bytes.
// classAREA::area_main: per-frame area work. Runs the area script and the
// wind, checks the message and door triggers, then carries out a pending
// request (area jump, event, game over and so on) by filling in the game
// work, and keeps the lens flare in step with the weather flag.

#ifndef RECOVERED_AREA_MAIN_CPP
#define RECOVERED_AREA_MAIN_CPP

#include "include/vu0.h"

class classWIND;

struct GAME_WORK {
    unsigned char _pad_0[0xd9];
    unsigned char mD9;             // +0xd9
    unsigned char _pad_da[0xe4 - 0xda];
    short mE4;                     // +0xe4
    unsigned char _pad_e6[4];
    unsigned short mEa;            // +0xea
    unsigned char _pad_ec[9];
    unsigned char mF5;             // +0xf5
    unsigned char _pad_f6[2];
    unsigned char mF8;             // +0xf8
    unsigned char mF9;             // +0xf9
    unsigned char mFa;             // +0xfa
    unsigned char _pad_fb[3];
    unsigned char mFe;             // +0xfe
    unsigned char mFf;             // +0xff
    unsigned char _pad_100[2];
    unsigned char m102;            // +0x102
    unsigned char _pad_103[7];
    unsigned char m10a;            // +0x10a
};

class classAREA {
public:
    unsigned char mRno[4];         // +0x00
    unsigned char _pad_4;
    unsigned char m05;             // +0x05
    unsigned char _pad_6[0x35 - 6];
    unsigned char m35;             // +0x35
    unsigned char m36;             // +0x36
    unsigned char m37;             // +0x37
    unsigned char _pad_38[0x60 - 0x38];
    unsigned char *mpFlare;        // +0x60
    unsigned char mTrigger;        // +0x64
    unsigned char mReq;            // +0x65
    unsigned char mReq_p0;         // +0x66
    unsigned char mReq_p1;         // +0x67
    unsigned short mReq_area;      // +0x68
    void area_main(void);
};

extern "C" {
void move(classWIND *);
unsigned int trigger_mess(classAREA *);
unsigned int trigger_door(classAREA *);
unsigned char *Set_lens_flare(unsigned char);
void Kill_lens_flare(unsigned char *);
}

extern classWIND DAT_005231e0;
extern GAME_WORK DAT_004be200;
extern void (*DAT_004bf9c8)(classAREA *, int);
extern short DAT_004f573e;
extern unsigned char DAT_00552657;
extern unsigned int DAT_004ea16c;
#define FLAG (*(volatile unsigned int *)&DAT_004ea16c)
extern unsigned int DAT_004e6984;
extern sceVu0FVECTOR DAT_004e69c0;

void classAREA::area_main(void)
{
    sceVu0FVECTOR pos;

    switch (m35) {
    case 0:
        if (DAT_004bf9c8 != 0) {
            DAT_004bf9c8(this, 1);
        }
        move(&DAT_005231e0);
        mTrigger = 0;
        if (trigger_mess(this)) {
            mTrigger |= 4;
        } else if (trigger_door(this)) {
            mTrigger |= 2;
        } else if (DAT_004f573e == 3 && mReq == 0) {
            mReq = 4;
            mReq_area = 9;
            mReq_p0 = m05;
            DAT_00552657 = 1;
            mTrigger |= 8;
        }
        if (mReq) {
            FLAG &= ~0x8000;
            FLAG &= ~0x1000000;
            FLAG &= ~0x1000;
            FLAG &= ~0x20;
            FLAG &= ~0x800;
        }
        switch (mReq) {
        case 0:
            break;
        case 1:
            mReq = 0;
            m35 = 1;
            m37 = 0;
            m36 = 0;
            DAT_004ea16c |= 0x1000000;
            DAT_004be200.mEa = mReq_area;
            DAT_004be200.mF5 = mReq_p0;
            if (mReq_p1 != 255) {
                DAT_004be200.mE4 = mReq_p1;
            }
            DAT_004be200.mFa = 1;
            break;
        case 5:
            mReq = 0;
            m35 = 1;
            m37 = 0;
            m36 = 0;
            DAT_004ea16c |= 0x8000;
            DAT_004be200.mEa = mReq_area;
            DAT_004be200.mF5 = mReq_p0;
            if (mReq_p1 != 255) {
                DAT_004be200.mE4 = mReq_p1;
            }
            DAT_004be200.mFa = 1;
            break;
        case 2:
            mReq = 0;
            m35 = 1;
            m37 = 0;
            m36 = 0;
            break;
        case 4:
            mReq = 0;
            DAT_004ea16c |= 0x800;
            DAT_004be200.mF8 = 5;
            DAT_004be200.mFf = mReq_p0;
            DAT_004be200.mEa = mReq_area;
            DAT_004be200.mFa = 1;
            switch (DAT_004be200.mEa) {
            case 15:
                m35 = 1;
                m37 = 0;
                m36 = 0;
                DAT_004be200.mF9 = 0;
                break;
            case 14:
                DAT_004be200.mF9 = 1;
                DAT_004be200.mFe = (mReq_p0 & 0xf) << 4;
                if (mReq_p1 != 15) {
                    DAT_004be200.mFe |= mReq_p1 & 0xf;
                }
                break;
            case 13:
                DAT_004be200.mF9 = 2;
                DAT_004be200.mFe = mReq_p0;
                DAT_004be200.m102 = mReq_p0;
                break;
            case 12:
                DAT_004be200.mF9 = 3;
                DAT_004be200.mF5 = mReq_p0;
                break;
            case 11:
                DAT_004be200.mF9 = 4;
                DAT_004be200.mD9 = mReq_p0;
                DAT_004be200.mF5 = mReq_p0;
                break;
            case 10:
                DAT_004be200.mF9 = 5;
                break;
            case 9:
                DAT_004be200.mF9 = 6;
                DAT_004be200.m10a = mReq_p0;
                break;
            case 8:
                DAT_004be200.mF9 = 7;
                break;
            case 7:
                DAT_004be200.mF9 = 8;
                DAT_004be200.mFe = mReq_p0;
                break;
            case 6:
                DAT_004be200.mF9 = 9;
                break;
            }
            break;
        case 3:
            mReq = 0;
            m35 = 1;
            m37 = 0;
            m36 = 0;
            DAT_004be200.mF8 = 4;
            DAT_004ea16c |= 0x1000;
            DAT_004be200.mFf = mReq_p0;
            DAT_004be200.mFa = 1;
            break;
        }
        if (DAT_004e6984 & 0x2000) {
            if (mpFlare == 0) {
                sceVu0CopyVector(pos, DAT_004e69c0);
                mpFlare = Set_lens_flare(0);
            }
        } else if (mpFlare != 0) {
            Kill_lens_flare(mpFlare);
            mpFlare = 0;
        }
        break;
    case 1:
        break;
    }
}

#endif
