// Recovered from pl_common.cpp: Pl_move_quickturn at 0x163790, 608 bytes.
// player quick turn: turn motion by input side, end resets rno

#ifndef RECOVERED_PL_MOVE_QUICKTURN_CPP
#define RECOVERED_PL_MOVE_QUICKTURN_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, int attr);
    void frame_add_set(int, unsigned int);
    void null_dir_y_hosei(short dir);
    void move_sub_rotate_y(short dir, unsigned int work_attr);
};

class classPLAYER {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno;                 // +0x14
    unsigned char _pad_15;
    unsigned char mRno0;                // +0x16
    unsigned char mRno1;                // +0x17
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;           // +0x20
    unsigned char _pad_28[0xb2 - 0x28];
    short mDir_y;                       // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;       // +0x21c
    unsigned char _pad_220[0x6bc - 0x220];
    short mInput_dir;                   // +0x6bc
};

extern "C" int Dir_value_get(int);

extern int DAT_005233a4;

unsigned int Pl_move_quickturn(classPLAYER *pPl)
{
    unsigned int result;

    DAT_005233a4 = 2;
    result = 0;
    switch (pPl->mRno0) {
    case 0:
        switch (pPl->mRno1) {
        case 0:
            if (Dir_value_get(pPl->mDir_y - pPl->mInput_dir + 2048) > 0) {
                pPl->mpMotion->set(0xa03, 0x40040);
            } else {
                pPl->mpMotion->set(0xa04, 0x40040);
            }
            break;
        case 1:
            if (Dir_value_get(pPl->mDir_y - pPl->mInput_dir + 2048) > 0) {
                pPl->mpMotion->set(0xa22, 0x40040);
            } else {
                pPl->mpMotion->set(0xa21, 0x40040);
            }
            break;
        }
        pPl->mpMotion->frame_add_set(512, 0);
        pPl->mRno0++;
    case 1:
        if (pPl->mpMotion->end_check(0)) {
            pPl->mpMotion->null_dir_y_hosei((pPl->mDir_y + 2048) & 0xfff);
            pPl->mpMotion->move_sub_rotate_y(2048, 0);
            switch (pPl->mRno1) {
            case 0:
                pPl->mpMotion->set(0xa00, 0x2040);
                *(unsigned int *)&pPl->mRno = pPl->mRno;
                break;
            case 1:
                pPl->mpMotion->set(0xa1f, 0x2040);
                *(unsigned int *)&pPl->mRno = pPl->mRno + 0x200;
                break;
            }
            result = 1;
        }
        break;
    }
    switch (pPl->mRno1) {
    case 0:
        pPl->mCondition |= 2;
        break;
    case 1:
        pPl->mCondition |= 0x84;
        break;
    }
    return result;
}

#endif
