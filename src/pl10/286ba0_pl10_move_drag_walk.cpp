// Recovered from pl10.cpp: pl10_move_drag_walk at 0x286ba0, 832 bytes.
// group3 clean C

#ifndef RECOVERED_PL10_MOVE_DRAG_WALK_CPP
#define RECOVERED_PL10_MOVE_DRAG_WALK_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int);
    virtual void set(int, int);
    unsigned int frame_no_get(unsigned int);
    unsigned int frame_no_max_get(unsigned int);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;          // +0x16
    unsigned char mRno3;          // +0x17
    unsigned char _pad_18[8];
    unsigned long mCondition;     // +0x20
    unsigned char _pad_28[0xb2 - 0x28];
    short mRot_y;                 // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x6bc - 0x220];
    short mDrag_dir;              // +0x6bc

    int com_wep_ex_motion_calc(int);
    void com_wep_ex_motion_set(int, int);
    void com_motion_rate_set(float, unsigned int);
};

class classPLAYER : public classCHARACTER {
};

int Dir_diff_get(int, int);
void Dir_move(short *, short, short);

extern int DAT_005233a4;

#define ABS(x) ((x) < 0 ? -(x) : (x))

int pl10_move_drag_walk(classPLAYER *pPl)
{
    int dir;
    unsigned int frame0;
    unsigned int frame2;
    unsigned int max;
    unsigned int attr0;
    unsigned int attr2;
    float rate;
    int d;

    DAT_005233a4 = 32;
    dir = ((pPl->mRot_y - pPl->mDrag_dir) & 0xfff) >> 10;
    if (!pPl->mRno2) {
        pPl->mRno2++;
        frame0 = 0;
        frame2 = 0;
        pPl->mRno3 = 255;
    } else {
        frame0 = pPl->mpMotion_spline->frame_no_get(0);
        frame2 = pPl->mpMotion_spline->frame_no_get(2);
    }
    max = pPl->mpMotion_spline->frame_no_max_get(0);
    attr0 = 0x4000;
    attr2 = attr0;
    switch (dir) {
    case 0:
    case 1:
        attr0 = 64;
        attr2 = 0x402;
        if (pPl->mRno3 == 2) {
            frame2 = max - frame0;
            attr2 |= 0x10;
        }
        rate = (float)(((pPl->mRot_y - pPl->mDrag_dir) & 0xfff) - 1024) / 1024.0f;
        d = ABS(Dir_diff_get(pPl->mRot_y, pPl->mDrag_dir - 2048));
        Dir_move(&pPl->mRot_y, pPl->mDrag_dir - 2048, d / 128);
        break;
    case 2:
    case 3:
        attr0 = 192;
        attr2 = 0x402;
        if (pPl->mRno3 == 1) {
            attr2 |= 0x10;
            frame2 = frame0 + (max >> 1);
        }
        rate = (float)(3072 - ((pPl->mRot_y - pPl->mDrag_dir) & 0xfff)) / 1024.0f;
        d = ABS(Dir_diff_get(pPl->mRot_y, pPl->mDrag_dir - 2048));
        Dir_move(&pPl->mRot_y, pPl->mDrag_dir - 2048, d / 128);
        break;
    }
    if (pPl->mRno3 != dir) {
        pPl->mRno3 = dir;
        pPl->com_wep_ex_motion_set(pPl->com_wep_ex_motion_calc(0), 0);
        pPl->mpMotion_spline->set(frame0 << 16 | 0xa5c, attr0);
        pPl->mpMotion_spline->set(frame2 << 16 | 0xa59, attr2 | 4);
    }
    if (dir == 1 || dir == 2) {
        pPl->com_motion_rate_set(rate, 2);
    } else {
        pPl->com_motion_rate_set(0.0f, 2);
    }
    pPl->mCondition |= 0x80002;
    return 0;
}

#endif
