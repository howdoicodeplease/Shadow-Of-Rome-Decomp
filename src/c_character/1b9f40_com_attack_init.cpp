// Recovered from c_character.cpp: com_attack_init at 0x1b9f40, 304 bytes.

// Recovered from c_character.cpp: classCHARACTER::com_attack_init at 0x1b9f40, 304 bytes.
// Starts a common attack. For group 0 characters it tracks the combo: the
// count keeps rising while the same attack is repeated within the combo
// window (or while condition bit 30 holds), otherwise it resets, and the
// window restarts at 20 frames. Then it stores the attack, resets its state
// and the hit stop, picks the attack program and restores normal motion
// speed.

#ifndef RECOVERED_COM_ATTACK_INIT_CPP
#define RECOVERED_COM_ATTACK_INIT_CPP

class classMOTION_SPLINE {
public:
    void frame_add_set(int add, unsigned int work_attr);
};

class classCHARACTER {
public:
    unsigned char mBe_flag;                 // +0x0
    unsigned char mGroup;                   // +0x1
    unsigned char _pad_2[0x28 - 2];
    unsigned long mCondition_old;           // +0x28
    unsigned char _pad_30[0x21c - 0x30];
    classMOTION_SPLINE *mpMotion_spline;    // +0x21c
    unsigned char _pad_220[0x5d9 - 0x220];
    signed char mHit_stop_disable_flag;     // +0x5d9
    short mHit_stop_frame_add;              // +0x5da
    short mHit_stop_timer;                  // +0x5dc
    short mHit_stop_cnt;                    // +0x5de
    short mHit_slow_timer;                  // +0x5e0
    short mHit_slow_cnt;                    // +0x5e2
    unsigned char _pad_5e4[0x620 - 0x5e4];
    signed char mCom_attack_id;             // +0x620
    signed char mCom_attack_type;           // +0x621
    short mCom_attack_timer;                // +0x622
    signed char mCom_attack_rno0;           // +0x624
    signed char mCom_attack_rno1;           // +0x625
    signed char mCom_attack_rno2;           // +0x626
    signed char mCom_attack_rno3;           // +0x627
    int *mpCom_attack_prog_adr;             // +0x628
    unsigned char _pad_62c[0x64c - 0x62c];
    signed char mCom_attack_combo_count;    // +0x64c
    signed char mCom_attack_combo_count_old; // +0x64d
    signed char mCom_attack_combo_timer;    // +0x64e
    signed char mCom_attack_em_ctrl_no;     // +0x64f
    signed char mCom_attack_id_old;         // +0x650

    void com_attack_init(int id, int type, int timer);
};

extern int *DAT_00437630[];

void classCHARACTER::com_attack_init(int id, int type, int timer)
{
    mCom_attack_id_old = mCom_attack_id;
    if (mGroup == 0) {
        if (mCom_attack_combo_timer < 15 || mCom_attack_id == id) {
            mCom_attack_combo_count_old = 0;
        } else {
            mCom_attack_combo_count_old = mCom_attack_combo_count + 1;
        }
        if (mCom_attack_combo_count < 0 || mCom_attack_id != id) {
            mCom_attack_combo_count = 0;
        } else if (!(mCondition_old & 0x40000000)) {
            if (mCom_attack_combo_timer == 0) {
                mCom_attack_combo_count = 0;
            } else {
                mCom_attack_combo_count++;
            }
        } else {
            mCom_attack_combo_count++;
        }
        mCom_attack_combo_timer = 20;
    } else {
        mCom_attack_combo_count = 0;
        mCom_attack_combo_count_old = 0;
        mCom_attack_combo_timer = 0;
    }
    mCom_attack_id = id;
    mCom_attack_type = type;
    mCom_attack_timer = timer;
    mCom_attack_rno0 = 0;
    mCom_attack_rno1 = 0;
    mCom_attack_rno2 = 0;
    mCom_attack_rno3 = 0;
    mCom_attack_em_ctrl_no = 0;
    mpCom_attack_prog_adr = DAT_00437630[mCom_attack_id];
    mHit_stop_disable_flag = 0;
    mHit_stop_frame_add = 256;
    mHit_stop_timer = 0;
    mHit_stop_cnt = 0;
    mHit_slow_timer = 0;
    mHit_slow_cnt = 0;
    mpMotion_spline->frame_add_set(mHit_stop_frame_add, 0);
}

#endif
