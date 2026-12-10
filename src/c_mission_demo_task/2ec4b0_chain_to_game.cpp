// Recovered from c_mission_demo_task.cpp: chain_to_game at 0x2ec4b0, 384 bytes.
// inline image_del, case 0 falls into 1

#ifndef RECOVERED_CHAIN_TO_GAME_CPP
#define RECOVERED_CHAIN_TO_GAME_CPP

// classMISSION_DEMO_TASK::chain_to_game at 0x2ec4b0, 384 bytes.

#ifndef RECOVERED_MDT_CHAIN_TO_GAME_CPP
#define RECOVERED_MDT_CHAIN_TO_GAME_CPP

class classFADE_TASK {
public:
    int fade_out(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
    int fade_check();
};

class classHEAP {
public:
    void free(void *p);
};

class classTASK {
public:
    void chain(void (*func)());
};

class classMISSION_DEMO_IMAGE {
public:
    unsigned char _pad_0[0x28];
    classMISSION_DEMO_IMAGE *mpBack;   // +0x28
    classMISSION_DEMO_IMAGE *mpNext;   // +0x2c
};

class classMISSION_DEMO_TASK {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char _pad_4[0xe - 4];
    short mTimer;                      // +0xe
    classMISSION_DEMO_IMAGE *mpTop;    // +0x10
    void image_del(classMISSION_DEMO_IMAGE *pList);
    void image_entry();
    void chain_to_game();
};

extern classFADE_TASK DAT_00503b40;
extern classHEAP DAT_004bd6c0;
extern classTASK DAT_004bd720;
extern int DAT_004ea184[5];
extern int DAT_004ea170[5];

void Game_main();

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

void classMISSION_DEMO_TASK::chain_to_game()
{
    classMISSION_DEMO_IMAGE *pList;

    switch (mRno2) {
    case 0:
        while ((pList = mpTop) != 0)
            image_del(pList);
        mRno2 = 1;
        DAT_00503b40.fade_out(30, 0, 0, 255, 0xfffffd);
    case 1:
        if (DAT_00503b40.fade_check() == 0) {
            int i;
            mRno0 = 0;
            mRno1 = 0;
            mRno2 = 0;
            mRno3 = 0;
            mTimer = 0;
            for (i = 0; i < 5; i++) {
                DAT_004ea184[i] = 0;
                DAT_004ea170[i] = 0;
            }
            DAT_004bd720.chain(Game_main);
        } else {
            image_entry();
        }
        break;
    }
}

#endif

#endif
