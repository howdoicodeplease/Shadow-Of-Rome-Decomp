// Recovered from c_complete_demo_task.cpp: move_main at 0x3111a0, 496 bytes.
// complete demo move_main; case 4 returns before image_entry

// classCOMPLETE_DEMO_TASK::move_main at 0x3111a0, 496 bytes.

#ifndef RECOVERED_MOVE_MAIN_CPP
#define RECOVERED_MOVE_MAIN_CPP

class classMESSAGE {
public:
    int queue(short id, unsigned char type, unsigned int flg);
};

class classSAVELOAD {
public:
    int save(unsigned char mode);
};

class classSCREFC {
public:
    unsigned int move();
};

class classCOMPLETE_DEMO_TASK {
public:
    unsigned char mRno0;           // +0x00
    unsigned char mRno1;           // +0x01
    unsigned char mRno2;           // +0x02
    unsigned char mRno3;           // +0x03
    unsigned char _pad_4[6];
    short mTimer;                  // +0x0a
    void image_entry();
    void move_main();
};

extern classMESSAGE DAT_004f0830;
extern classSAVELOAD DAT_00558580;
extern classSCREFC DAT_00547280;
extern signed char DAT_004be2ff;
extern int DAT_004be314;
extern unsigned char DAT_0055140f;
extern short DAT_004f573e;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

void classCOMPLETE_DEMO_TASK::move_main()
{
    switch (mRno2) {
    case 0:
        mRno2++;
        break;
    case 1:
        mTimer = 120;
        mRno2++;
        break;
    case 2:
        if (--mTimer == 0) {
            if (DAT_004be2ff == 13) {
                DAT_004f0830.queue(741, DAT_0055140f ? 3 : 0, 0);
            } else {
                DAT_004f0830.queue(736, DAT_0055140f ? 3 : 0, 0);
            }
            mRno2++;
        }
        if (mTimer == 1) {
            se_call(0x7000400, (unsigned int)this, 0, 0, 0, 0);
        }
        break;
    case 3:
        switch (DAT_004f573e) {
        case 1:
            mRno2++;
            break;
        case 2:
            mRno1 = 2;
            mRno2 = 0;
            break;
        }
        break;
    case 4:
        if (DAT_004be2ff == 13) {
            DAT_004be314 = 0;
        }
        if (DAT_00558580.save(1)) {
            mRno1 = 2;
            mRno2 = 0;
        }
        return;
    }
    image_entry();
    DAT_00547280.move();
}

#endif
