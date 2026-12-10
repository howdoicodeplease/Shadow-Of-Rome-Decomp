// Recovered from c_jump_map_task.cpp: move_main at 0x30dd90, 592 bytes.
// big10 clean C

#ifndef RECOVERED_MOVE_MAIN_CPP
#define RECOVERED_MOVE_MAIN_CPP

// classJUMP_MAP_TASK::move_main  0x30dd90  (592 bytes)
// from c_jump_map_task.cpp.  Area-jump map screen: waits for the fade, shows
// the help message once, lets the player pick an area, plays the selected
// area's sprite effect, then hands over to the jump.

class classFADE_TASK {
public:
    unsigned int fade_check(void);
};

class classMESSAGE {
public:
    void set(short no, unsigned char mode, unsigned int attr);
};

class classANM_SPR {
public:
    void get_spr_gp_size(int *pos, unsigned int id, unsigned int mode, int flag);
    int work_set(int no, unsigned int id, int x, int y, int z, int pri, unsigned int col, int sx, int sy);
    int work_move(int no);
};

struct JMP_AREA {
    unsigned short mArea_no;            // +0x0
    unsigned char _pad_2[2];
    unsigned short mSpr_id;             // +0x4
    unsigned char _pad_6[2];
};

class classJUMP_MAP_TASK {
public:
    unsigned char mRno0;                // +0x0
    unsigned char mRno1;                // +0x1
    unsigned char mRno2;                // +0x2
    unsigned char _pad_3[5];
    classANM_SPR *mpSpr;                // +0x8
    classANM_SPR *mpAnm;                // +0xc
    JMP_AREA *mpArea;                   // +0x10
    signed char mSel0;                  // +0x14
    signed char mSel1;                  // +0x15
    short m16;                          // +0x16
    unsigned char _pad_18[2];
    short mCur;                         // +0x1a
    short mArea_num;                    // +0x1c
    short mTimer;                       // +0x1e
    short m20;                          // +0x20
    short m22;                          // +0x22
    int mWork_no;                       // +0x24
    int select_auto(void);
    void trans(void);
    void move_main(void);
};

extern classFADE_TASK DAT_00503b40;
extern classMESSAGE DAT_004f0830;
extern unsigned int DAT_004bd318;
extern unsigned int DAT_004ea170;
extern unsigned char DAT_0055140f;
extern unsigned int DAT_0055223c;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

void classJUMP_MAP_TASK::move_main(void)
{
    int ipos[4];
    unsigned int trg;

    if (!(DAT_004ea170 & 0x800000)) {
        trg = DAT_004bd318;
        switch (mRno2) {
        case 0:
            if (!DAT_00503b40.fade_check())
                mRno2 = 1;
            break;
        case 1:
            mRno2 = 2;
            if (!(DAT_0055223c & 0x400) && mSel0 < 0) {
                DAT_0055223c |= 0x400;
                DAT_004f0830.set(829, DAT_0055140f ? 3 : 0, 0);
            }
        case 2:
            if (select_auto() == 1) {
                mRno2 = 3;
                mpSpr->get_spr_gp_size(ipos, mpArea[mCur].mSpr_id, 4, 1);
                ipos[0] += ipos[2] >> 1;
                ipos[1] += ipos[3] >> 1;
                mWork_no = mpAnm->work_set(0, 4, ipos[0] + 256, ipos[1] + 224, 0xfffff9, 3, 0x80808080, 256, 256);
                se_call(0x1150c00, (unsigned int)this, 0, 0, 0, 0);
            }
            break;
        case 3:
            if (mWork_no >= 0 && mpAnm->work_move(mWork_no)) {
                mRno2 = 4;
                mTimer = 120;
                se_call(0x150c00, (unsigned int)this, 0, 0, 0, 0);
            }
            break;
        case 4:
            if (mTimer-- < 0 || (trg & 1)) {
                mRno1 = 2;
                mRno2 = 0;
            }
            break;
        }
    }
    trans();
}

#endif
