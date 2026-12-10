// Recovered from c_adj_obj.cpp: init at 0x1720d0, 212 bytes.
// tooling thread clean C

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

// classADJ_OBJ::init (0x1720d0)

class classHEAP {
public:
    void *malloc(unsigned int size, int align);
};

class classWORK_CORE;

struct ADJ_OBJ_WORK {
    unsigned char mFlag;            // +0x00
    unsigned char mStat;            // +0x01
    unsigned char _pad_2[0xa0 - 2];
};

void Vu0_make_matrix_Y(float (*m)[4], short angle);

extern classHEAP DAT_004bd6c0;

class classADJ_OBJ {
public:
    unsigned char mWork_num;        // +0x00
    unsigned char mFlag;            // +0x01
    unsigned char _pad_2[2];
    ADJ_OBJ_WORK *mpWork;           // +0x04
    classWORK_CORE *mpParent;       // +0x08
    unsigned int mAttr0;            // +0x0c
    unsigned int mAttr;             // +0x10
    unsigned short m14;             // +0x14
    unsigned short m16;             // +0x16
    unsigned char m18;              // +0x18
    unsigned char _pad_19[7];
    unsigned int m20;               // +0x20
    unsigned int m24;               // +0x24
    unsigned int m28;               // +0x28
    unsigned char _pad_2c[0x14];
    float mMtx[4][4];               // +0x40
    ADJ_OBJ_WORK *init(classWORK_CORE *pParent, int work_num, unsigned int attr);
};

ADJ_OBJ_WORK *classADJ_OBJ::init(classWORK_CORE *pParent, int work_num, unsigned int attr)
{
    ADJ_OBJ_WORK *pWork;

    mWork_num = work_num;
    mpParent = pParent;
    mFlag = 0;
    mAttr = attr;
    mAttr0 = attr;
    m14 = 0;
    m16 = 0;
    m20 = 0;
    m24 = 0;
    m28 = 0;
    Vu0_make_matrix_Y(mMtx, 4);
    m18 = 0;
    mpWork = (ADJ_OBJ_WORK *)DAT_004bd6c0.malloc(work_num * sizeof(ADJ_OBJ_WORK), 16);
    pWork = mpWork;
    if (pWork == 0) {
        mWork_num = 0;
        return 0;
    }
    if (work_num--) {
        do {
            pWork->mStat = 0;
            pWork->mFlag = 0;
            pWork++;
        } while (work_num--);
    }
    return mpWork;
}

#endif
