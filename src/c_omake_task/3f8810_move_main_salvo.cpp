// Recovered from c_omake_task.cpp: move_main_salvo at 0x3f8810, 328 bytes.
// small thread: classOMAKE_TASK::move_main_salvo

#ifndef RECOVERED_MOVE_MAIN_SALVO_CPP
#define RECOVERED_MOVE_MAIN_SALVO_CPP

// classOMAKE_TASK::move_main_salvo  0x3f8810  (328 bytes)  from c_omake_task.cpp
// Extras menu, salvo list page: open it once the fade is done, run it
// until it closes, then fade back to the extras top page.

class classFADE_TASK {
public:
    unsigned int fade_check(void);
};

class classSALVO_LIST {
public:
    int init(unsigned char mode);
    int main(void);
    void exit(void);
    void trans(void);
};

class classOMAKE_TASK {
public:
    unsigned char mRno0;    // +0x0
    unsigned char mRno1;    // +0x1
    unsigned char mRno2;    // +0x2
    unsigned char mRno3;    // +0x3
    void move_main_salvo(void);
    void trans_top(void);
};

extern classFADE_TASK DAT_00503b40;
extern classSALVO_LIST DAT_00568940;
extern unsigned int DAT_004ea168;

void classOMAKE_TASK::move_main_salvo(void)
{
    switch (mRno3) {
    case 0:
        if (!DAT_00503b40.fade_check()) {
            if (DAT_00568940.init(1)) {
                DAT_004ea168 |= 0x10000;
                mRno3 = 1;
            } else {
                mRno3 = 2;
            }
        }
        break;
    case 1:
        if (DAT_00568940.main()) {
            DAT_00568940.exit();
            mRno3 = 2;
        }
        break;
    case 2:
        if (!DAT_00503b40.fade_check()) {
            DAT_004ea168 &= ~0x10000;
            mRno0 = 1;
            mRno1 = 0;
            mRno2 = 0;
            mRno3 = 1;
        }
        break;
    }
    if (mRno1 == 1 && mRno3 == 0)
        trans_top();
    else
        DAT_00568940.trans();
}

#endif
