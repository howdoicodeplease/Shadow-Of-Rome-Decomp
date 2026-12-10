// Recovered from c_adj_scr.cpp: init at 0x157a70, 244 bytes.
// group1 clean C

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

// Recovered from c_adj_scr.cpp: classADJ_SCR_CYLINDER::init at 0x157a70, 244 bytes.
// Sets up a cylinder collision: owner, position pointers, an 0x50-byte work
// block from the heap, then one work entry of this radius and height.

class classADJ_SCR_MAN;

class classHEAP {
public:
    void *malloc(unsigned int, int);
};

extern classHEAP DAT_004bd6c0;
extern "C" void *ext_00125d58(void *, int, int);

class classADJ_SCR_CYLINDER {
public:
    classADJ_SCR_MAN *mpManager;   // +0x00
    void *mpParent;                // +0x04
    float (*mpPos)[4];             // +0x08
    float (*mpOld)[4];             // +0x0c
    int m10;
    int mWork_ok;                  // +0x14
    int m18;                       // +0x18
    void *mpWork;                  // +0x1c
    float mScale;                  // +0x20
    int m24;                       // +0x24
    void init(classADJ_SCR_MAN *pManager, float (*pPos)[4], float (*pOld)[4], float rad, float upper, float lower, void *pParent);
    void *work_entry(float, float, float, float, float, float, int);
    void prepare();
};

void classADJ_SCR_CYLINDER::init(classADJ_SCR_MAN *pManager, float (*pPos)[4], float (*pOld)[4], float rad, float upper, float lower, void *pParent)
{
    mpManager = pManager;
    mpParent = pParent;
    mpPos = pPos;
    mpOld = pOld;
    mWork_ok = 0;
    m18 = 0;
    mpWork = 0;
    m18 = 0;
    mpWork = DAT_004bd6c0.malloc(0x50, 0x10);
    if (mpWork == 0) {
        mWork_ok = 0;
    } else {
        ext_00125d58(mpWork, 0, 0x50);
        mWork_ok = 1;
    }
    m24 = 0;
    mScale = 1.0f;
    work_entry(rad, upper, lower, 0.0f, 0.0f, 0.0f, 0);
    if (mpPos != 0) {
        prepare();
    }
}

#endif
