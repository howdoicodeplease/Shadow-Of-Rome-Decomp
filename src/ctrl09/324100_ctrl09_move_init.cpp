// Recovered from ctrl09.cpp: ctrl09_move_init at 0x324100, 224 bytes.
// sibling clone of 0x38aeb0 ctrl1c_move_init (tools/siblings.py)

#ifndef RECOVERED_CTRL09_MOVE_INIT_CPP
#define RECOVERED_CTRL09_MOVE_INIT_CPP

// Sibling clone of ctrl1c_move_init (0x38aeb0) onto ctrl09_move_init (0x324100) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from ctrl1c.cpp: ctrl09_move_init at 0x38aeb0, 224 bytes.
// ctrl09_move_init matched (group2)

#ifndef RECOVERED_CTRL1C_MOVE_INIT_CPP
#define RECOVERED_CTRL1C_MOVE_INIT_CPP

// ctrl09_move_init at 0x38aeb0 (ctrl1c.cpp).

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
    unsigned char _pad_18[0x78];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x244 - 0xa0];
    float mSpd_y;                   // +0x244
    unsigned char _pad_248[0x384 - 0x248];
    classHIT mHit;                  // +0x384
    int m3b0;                       // +0x3b0
    int m3b4;                       // +0x3b4
};

extern "C" HIT_WORK * init(classHIT *, classOBJ_MODEL *, int);
extern "C" HIT_WORK * hit_work_set(classHIT *, int, int, void *, float *, float *, float, float, int, float);

void ctrl09_move_init(classCTRL * pCtrl)
{
    init(&pCtrl->mHit, (classOBJ_MODEL *)pCtrl, 3);
    hit_work_set(&pCtrl->mHit, 0, 9, pCtrl, pCtrl->mPos, pCtrl->mPos, 0.0f, 0.0f, 1, 1.0f);
    hit_work_set(&pCtrl->mHit, 1, 4, pCtrl, pCtrl->mPos, pCtrl->mPos, 0.0f, 0.0f, 1, 1.0f);
    hit_work_set(&pCtrl->mHit, 2, 4, pCtrl, pCtrl->mPos, pCtrl->mPos, 0.0f, 0.0f, 1, 1.0f);
    pCtrl->mSpd_y = 8.0f;
    pCtrl->m3b0 = 0;
    pCtrl->m3b4 = 0;
    pCtrl->mRno1 = 1;
    pCtrl->mRno2 = 0;
    pCtrl->mRno3 = 0;
}

#endif

#endif
