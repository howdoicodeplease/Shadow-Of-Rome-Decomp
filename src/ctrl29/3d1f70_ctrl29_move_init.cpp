// Recovered from ctrl29.cpp: ctrl29_move_init at 0x3d1f70, 228 bytes.
// group1 clean C

#ifndef RECOVERED_CTRL29_MOVE_INIT_CPP
#define RECOVERED_CTRL29_MOVE_INIT_CPP

// Recovered from ctrl29.cpp: ctrl29_move_init at 0x3d1f70, 228 bytes.
// In mode 1 it sets up one 100x100 hit sphere on the model root, then
// moves on to state 1.

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x68 - 1];
    unsigned short mDamage;         // +0x68
    unsigned char _pad_6a[0x70 - 0x6a];
    unsigned long mAttr;            // +0x70
};

struct CTRL_MODEL {
    unsigned char _pad_0[0x30];
    float m30[4];                   // +0x30
};

struct CTRL_DATA {
    unsigned char _pad_0[0xe0];
    CTRL_MODEL *mpModel;            // +0xe0
};

class classHIT;
class classOBJ_MODEL;

class classCTRL {
public:
    unsigned char _pad_0[4];
    unsigned char mMode;            // +0x04
    unsigned char _pad_5[0x15 - 5];
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x270 - 0x18];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x380 - 0x272];
    CTRL_DATA *mpData;              // +0x380
    unsigned char mHit[0x3b0 - 0x384]; // +0x384
};

extern "C" HIT_WORK *init(classHIT *, classOBJ_MODEL *, int);
extern "C" HIT_WORK *hit_work_set(classHIT *, int, int, int, void *, void *, float, float, int, float);
extern "C" HIT_WORK *get_hit_work_adr(classHIT *, int);

void ctrl29_move_init(classCTRL *pCtrl)
{
    switch (pCtrl->mMode) {
    case 0:
        break;
    case 1:
        if (pCtrl->mpData == 0) {
            return;
        }
        init((classHIT *)pCtrl->mHit, (classOBJ_MODEL *)pCtrl, 1);
        hit_work_set((classHIT *)pCtrl->mHit, 0, 9, (int)pCtrl,
                     pCtrl->mpData->mpModel->m30, pCtrl->mpData->mpModel->m30,
                     100.0f, 100.0f, 1, 1.0f);
        pCtrl->mTimer0 = 1;
        get_hit_work_adr((classHIT *)pCtrl->mHit, 0)->mAttr = 0x34001000008;
        get_hit_work_adr((classHIT *)pCtrl->mHit, 0)->mDamage = 0x7fff;
        break;
    }
    pCtrl->mRno1 = 1;
    pCtrl->mRno2 = 0;
    pCtrl->mRno3 = 0;
}

#endif
