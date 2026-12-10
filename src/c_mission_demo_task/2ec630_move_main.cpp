// Recovered from c_mission_demo_task.cpp: move_main at 0x2ec630, 2916 bytes.
// big10 clean C

#ifndef RECOVERED_MOVE_MAIN_CPP
#define RECOVERED_MOVE_MAIN_CPP

// classMISSION_DEMO_TASK::move_main  0x2ec630  (2916 bytes)
// The mission demo script: mCut holds the step (high nibble = scene, low
// nibble = sub step). Each scene adds its images, queues its message and
// waits for the images or the message window before going on; start skips
// to the game. Afterwards every image is moved and dead ones are freed.

struct IMG_DATA_TBL {
    unsigned char m0[24];
};

class classHEAP {
public:
    unsigned int *malloc(unsigned int size, int align_mask);
    void free(void *p);
};

class classMESSAGE {
public:
    int queue(short no, unsigned char list, unsigned int flag);
};

class classFADE_TASK {
public:
    int fade_in(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
    int fade_out(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
    int fade_check();
};

class classMISSION_DEMO_IMAGE {
public:
    unsigned char mType;                       // +0x0
    unsigned char m1;                          // +0x1
    unsigned char mStatus;                     // +0x2
    unsigned char _pad_3[0x28 - 3];
    classMISSION_DEMO_IMAGE *mpBack;           // +0x28
    classMISSION_DEMO_IMAGE *mpNext;           // +0x2c
    void init(IMG_DATA_TBL *pTbl);
    void move(unsigned char cut_no);
};

class classMISSION_DEMO_TASK {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char _pad_4[4];
    unsigned char mCut;                        // +0x8
    unsigned char mCut_trg;                    // +0x9
    unsigned char mCut_old;                    // +0xa
    unsigned char _pad_b;
    unsigned short mMess_no;                          // +0xc
    short mTimer;                              // +0xe
    classMISSION_DEMO_IMAGE *mpTop;            // +0x10
    void image_set(unsigned char type);
    void image_del(classMISSION_DEMO_IMAGE *pList);
    int image_end_check();
    void image_entry();
    void move_main();
};

extern unsigned int DAT_004bd2f4;
extern unsigned int DAT_004ea170;
extern short DAT_004f5742;
extern classHEAP DAT_004bd6c0;
extern classMESSAGE DAT_004f0830;
extern classFADE_TASK DAT_00503b40;
extern IMG_DATA_TBL DAT_00465ed0[];
extern char DAT_00547280[];

extern "C" void FUN_002e5460(void *);
void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

inline void classMISSION_DEMO_TASK::image_set(unsigned char type)
{
    classMISSION_DEMO_IMAGE *p;

    if ((p = (classMISSION_DEMO_IMAGE *)DAT_004bd6c0.malloc(48, 16)) != 0) {
        p->init(&DAT_00465ed0[type]);
        p->mType = type;
        if (mpTop == 0) {
            mpTop = p;
            p->mpBack = 0;
            p->mpNext = 0;
        } else {
            p->mpBack = mpTop->mpBack;
            p->mpNext = mpTop;
            mpTop->mpBack = p;
            mpTop = p;
        }
    }
}

inline void classMISSION_DEMO_TASK::image_del(classMISSION_DEMO_IMAGE *pList)
{
    classMISSION_DEMO_IMAGE *p;

    for (p = mpTop; p; p = p->mpNext) {
        if (p == pList) {
            if (pList->mpBack)
                pList->mpBack->mpNext = pList->mpNext;
            else
                mpTop = pList->mpNext;
            if (pList->mpNext)
                pList->mpNext->mpBack = pList->mpBack;
            break;
        }
    }
    DAT_004bd6c0.free(pList);
}

inline int classMISSION_DEMO_TASK::image_end_check()
{
    classMISSION_DEMO_IMAGE *p;

    for (p = mpTop; p; p = p->mpNext) {
        if (p->mStatus == 0) return 0;
    }
    return 1;
}

static inline unsigned int pad_get()
{
    return DAT_004bd2f4;
}

void classMISSION_DEMO_TASK::move_main()
{
    classMISSION_DEMO_IMAGE *pList;
    classMISSION_DEMO_IMAGE *pNext;
    unsigned int pad;

    pad = pad_get();
    if (!(DAT_004ea170 & 0x800000)) {
        if (mCut < 0x10) {
            switch (mCut & 0xf) {
            case 0:
                image_set(0);
                mCut = (mCut & 0xf0) + 0x10;
                break;
            }
        } else if (mCut < 0x20) {
            switch (mCut & 0xf) {
            case 0:
                image_set(1);
                mCut++;
            case 1:
                if (!image_end_check()) break;
                image_set(9);
                image_set(2);
                mCut = (mCut & 0xf0) + 0x10;
                break;
            }
        } else if (mCut < 0x30) {
            switch (mCut & 0xf) {
            case 0:
                if (!image_end_check()) break;
                mCut = (mCut & 0xf0) + 0x10;
                break;
            }
        } else if (mCut < 0x40) {
            switch (mCut & 0xf) {
            case 0:
                DAT_004f0830.queue(mMess_no++, 255, 0);
                mCut++;
                break;
            case 1:
                if (DAT_004f5742) break;
                image_set(3);
                image_set(4);
                image_set(5);
                mTimer = 64;
                mCut = (mCut & 0xf0) + 0x10;
                break;
            }
        } else if (mCut < 0x50) {
            switch (mCut & 0xf) {
            case 0:
                if (--mTimer == 0) mCut++;
                break;
            case 1:
                if (!image_end_check()) break;
                mCut = (mCut & 0xf0) + 0x10;
                break;
            }
        } else if (mCut < 0x60) {
            switch (mCut & 0xf) {
            case 0:
                DAT_004f0830.queue(mMess_no++, 255, 0);
                mCut++;
                break;
            case 1:
                if (DAT_004f5742) break;
                image_set(6);
                image_set(7);
                mCut = (mCut & 0xf0) + 0x10;
                break;
            }
        } else if (mCut < 0x70) {
            switch (mCut & 0xf) {
            case 0:
                if (!image_end_check()) break;
                mCut = (mCut & 0xf0) + 0x10;
                break;
            }
        } else if (mCut < 0x80) {
            switch (mCut & 0xf) {
            case 0:
                DAT_004f0830.queue(mMess_no++, 255, 0);
                mCut++;
                break;
            case 1:
                if (DAT_004f5742) break;
                DAT_00503b40.fade_out(30, 0, 0, 255, 0xfffffd);
                mCut++;
                break;
            case 2:
                if (DAT_00503b40.fade_check()) break;
                image_set(8);
                mCut = (mCut & 0xf0) + 0x10;
                DAT_00503b40.fade_in(10, 0, 0, 255, 0xfffffd);
                break;
            }
        } else if (mCut < 0x90) {
            switch (mCut & 0xf) {
            case 0:
                if (!image_end_check()) break;
                mCut++;
                break;
            case 1:
                DAT_004f0830.queue(mMess_no++, 255, 0);
                mCut++;
                break;
            case 2:
                if (DAT_004f5742) break;
                mCut++;
                break;
            case 3:
                if (!image_end_check()) break;
                se_call(0x4000400, (unsigned int)this, 0, 0, 0, 0);
                mRno1 = 2;
                mRno2 = 0;
                break;
            }
        }
        if (pad & 8) {
            mRno1 = 2;
            mRno2 = 0;
        }
        pList = mpTop;
        mCut_old = mCut_trg;
        mCut_trg = 0;
        while (pList) {
            pList->move(mCut);
            pNext = pList->mpNext;
            if (pList->mStatus == 0xff) {
                image_del(pList);
            }
            pList = pNext;
        }
    }
    image_entry();
    FUN_002e5460(DAT_00547280);
}

#endif
