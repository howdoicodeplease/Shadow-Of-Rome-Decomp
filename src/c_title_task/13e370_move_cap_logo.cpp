// Recovered from c_title_task.cpp: move_cap_logo at 0x13e370, 484 bytes.
// group2: classTITLE_TASK::move_cap_logo (move_alert_disp twin)

// classTITLE_TASK::move_cap_logo at 0x13e370, 484 bytes.

#ifndef RECOVERED_MOVE_CAP_LOGO_CPP
#define RECOVERED_MOVE_CAP_LOGO_CPP

class classFADE_TASK {
public:
    int fade_in(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
    int fade_out(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
    unsigned int fade_check(void);
};

class classTITLE_TASK {
public:
    unsigned char mRno0;                // +0x0
    unsigned char mRno1;                // +0x1
    unsigned char mRno2;                // +0x2
    unsigned char mRno3;                // +0x3
    unsigned char _pad_4[0x1c - 4];
    short mTimer;                       // +0x1c
    void move_cap_logo(void);
    void cap_logo_trans(unsigned int flag);
};

extern classFADE_TASK DAT_00503b40;
extern int DAT_004bd318;
extern unsigned int DAT_004ea170;

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void classTITLE_TASK::move_cap_logo(void)
{
    int skip = DAT_004bd318;

    switch (mRno2) {
    case 0:
        switch (mRno3) {
        case 0:
            mRno3 = 1;
            DAT_00503b40.fade_in(30, 0, 0, 255, 0xfffffd);
            se_call(0xe000e00, (unsigned int)this, 0, 0, 0, 0);
            break;
        case 1:
            if (DAT_00503b40.fade_check())
                break;
            mRno0 = 1;
            mRno1 = 5;
            mRno2 = 1;
            mRno3 = 0;
            break;
        }
        break;
    case 1:
        if (mTimer > 120) {
            mRno0 = 1;
            mRno1 = 5;
            mRno2 = 2;
            mRno3 = 0;
            mTimer = 0;
            break;
        }
        if (DAT_004ea170 & -0x8000)
            break;
        mTimer++;
        if (skip) {
            mRno0 = 1;
            mRno1 = 5;
            mRno2 = 2;
            mRno3 = 0;
        }
        break;
    case 2:
        switch (mRno3) {
        case 0:
            mRno3 = 1;
            mTimer = 0;
            DAT_00503b40.fade_out(30, 0, 0, 255, 0xfffffd);
            break;
        case 1:
            if (DAT_00503b40.fade_check())
                break;
            mRno0 = 1;
            mRno1 = 2;
            mRno2 = 0;
            mRno3 = 0;
            break;
        }
        break;
    }
    cap_logo_trans(0);
}

#endif
