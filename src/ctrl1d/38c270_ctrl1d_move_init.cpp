// Recovered from ctrl1d.cpp: ctrl1d_move_init at 0x38c270, 240 bytes.

#ifndef RECOVERED_CTRL1D_MOVE_INIT_CPP
#define RECOVERED_CTRL1D_MOVE_INIT_CPP

// Sibling clone of ctrl1c_move_init (0x38aeb0) onto ctrl1d_move_init (0x38c270) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from ctrl1c.cpp: ctrl1d_move_init at 0x38aeb0, 224 bytes.
// ctrl1d_move_init matched (group2)

#ifndef RECOVERED_CTRL1C_MOVE_INIT_CPP
#define RECOVERED_CTRL1C_MOVE_INIT_CPP

// ctrl1d_move_init at 0x38aeb0 (ctrl1c.cpp).

class classOBJ_MODEL;
struct HIT_WORK;

class classHIT {
public:
    unsigned char _pad_0[0x2c];
};

class classCTRL {
public:
    unsigned char _pad_0[21];
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char m18;              // +0x18
    unsigned char _pad_19[0x90 - 0x19];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x244 - 0xa0];
    float mSpd_y;                   // +0x244
    unsigned char _pad_248[0x384 - 0x248];
    classHIT mHit;                  // +0x384
    int m3b0;                       // +0x3b0
    int m3b4;                       // +0x3b4
};

extern "C" HIT_WORK * init(classHIT *, classOBJ_MODEL *, int);
extern "C" HIT_WORK * hit_work_set(classHIT *, int, int, int, float *, float *, float, float, int, float);
extern "C" void Set_honey_bee__FPvUiUsUi(void *, unsigned int, unsigned short, unsigned int);
extern unsigned int DAT_00552230;

void ctrl1d_move_init(classCTRL * pCtrl)
{
    init(&pCtrl->mHit, (classOBJ_MODEL *)pCtrl, 2);
    hit_work_set(&pCtrl->mHit, 0, 9, (int)pCtrl, pCtrl->mPos, pCtrl->mPos, 60.0f, 60.0f, 1, 1.0f);
    hit_work_set(&pCtrl->mHit, 1, 4, (int)pCtrl, pCtrl->mPos, pCtrl->mPos, 60.0f, 60.0f, 1, 1.0f);
    Set_honey_bee__FPvUiUsUi(pCtrl->mPos, 0x80808080, 40, 32);
    DAT_00552230 |= 0x20000000;
    if (pCtrl->m18 == 0) {
        pCtrl->mRno1 = 1;
        pCtrl->mRno2 = 0;
    } else {
        pCtrl->mRno1 = 1;
        pCtrl->mRno2 = 2;
    }
}

#endif

#endif
