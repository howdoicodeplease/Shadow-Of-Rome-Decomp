// Recovered from c_palselect_task.cpp: move_alert_disp at 0x32b170, 440 bytes.
// group2: classPALSELECT_TASK::move_alert_disp (pad mask -0x8000)

// classPALSELECT_TASK::move_alert_disp at 0x32b170, 440 bytes.

#ifndef RECOVERED_MOVE_ALERT_DISP_CPP
#define RECOVERED_MOVE_ALERT_DISP_CPP

class classFADE_TASK {
public:
    int fade_in(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
    int fade_out(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
    unsigned int fade_check(void);
};

class classPALSELECT_TASK {
public:
    unsigned char mRno0;                // +0x0
    unsigned char mRno1;                // +0x1
    unsigned char mRno2;                // +0x2
    unsigned char mRno3;                // +0x3
    unsigned char _pad_4[0x1c - 4];
    short mTimer;                       // +0x1c
    void move_alert_disp(void);
};

extern classFADE_TASK DAT_00503b40;
extern unsigned char DAT_00551413;
extern unsigned int DAT_004ea170;

void classPALSELECT_TASK::move_alert_disp(void)
{
    switch (mRno2) {
    case 0:
        switch (mRno3) {
        case 0:
            mRno3 = 1;
            DAT_00503b40.fade_in(20, 0, 0, 255, 0xfffffd);
            break;
        case 1:
            if (DAT_00503b40.fade_check())
                break;
            mRno0 = 1;
            mRno1 = 5;
            mRno2 = 1;
            mRno3 = 0;
            if (DAT_00551413 & 1)
                mTimer = 60;
            else
                mTimer = 120;
            break;
        }
        break;
    case 1:
        if (mTimer <= 0) {
            mRno0 = 1;
            mRno1 = 5;
            mRno2 = 2;
            mRno3 = 0;
            mTimer = 0;
            break;
        }
        if (DAT_004ea170 & -0x8000)
            break;
        mTimer--;
        break;
    case 2:
        switch (mRno3) {
        case 0:
            mRno3 = 1;
            mTimer = 0;
            DAT_00503b40.fade_out(20, 0, 0, 255, 0xfffffd);
            break;
        case 1:
            if (DAT_00503b40.fade_check())
                break;
            mRno0 = 2;
            mRno1 = 0;
            mRno2 = 0;
            mRno3 = 0;
            mTimer = 0;
            break;
        }
        break;
    }
}

#endif
